// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The benchmark harness of tests/bench.test.cpp and tools/perf_gate: a table of rows, each the medians per call
// of one function over 11 epochs of about 1 ms (at least min_epoch_iterations calls each). A row holds the time
// (steady_clock) and, where the kernel grants perf_event_open, the instructions, cycles, branches and branch
// misses of the calling thread in user space. The cost of reading the counters is taken off every counter, the
// loop's own instructions off the instructions and its one branch per call off the branches, so a row counts the
// call alone. Cycles are reference cycles where the CPU counts them, else core cycles. This is nanobench's
// method (github.com/martinus/nanobench, MIT), which measured the tables before.
#ifndef LIBQ_TESTS_BENCH_HARNESS_HPP
#define LIBQ_TESTS_BENCH_HARNESS_HPP

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <ostream>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <linux/perf_event.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <unistd.h>

namespace bench
{
  // Keeps v (and the work that made it) from being optimized away.
  template <class T>
  inline void do_not_optimize(const T& v)
  {
    asm volatile("" : : "r,m"(v) : "memory");
  }

  template <class T>
  inline void do_not_optimize(T& v)
  {
    asm volatile("" : "+m,r"(v) : : "memory");
  }

  // The counters of the calling thread, one perf_event group. Every counter or none: a table without them has
  // the time columns only.
  class counters
  {
  public:
    enum index
    {
      instructions,
      cycles,
      branches,
      branch_misses,
      count
    };
    using values = std::array<std::uint64_t, count>;

    static counters& get()
    {
      static counters c;
      return c;
    }

    bool ok() const { return Ok; }

    // Reference cycles tick at the base clock, so under turbo the IPC reads high; else core cycles.
    bool reference_cycles() const { return RefCycles; }

    void begin()
    {
      if (Ok)
        Ok = ioctl(Fd[0], PERF_EVENT_IOC_RESET, PERF_IOC_FLAG_GROUP) != -1
          && ioctl(Fd[0], PERF_EVENT_IOC_ENABLE, PERF_IOC_FLAG_GROUP) != -1;
    }

    // The counts since begin(), as read.
    values end()
    {
      std::array<std::uint64_t, 1 + count> raw{};
      if (Ok)
        Ok = ioctl(Fd[0], PERF_EVENT_IOC_DISABLE, PERF_IOC_FLAG_GROUP) != -1
          && read(Fd[0], raw.data(), sizeof raw) == static_cast<ssize_t>(sizeof raw);
      values v{};
      std::copy(raw.begin() + 1, raw.end(), v.begin());
      return v;
    }

    // The counts of n calls alone: less the cost of reading them, the instructions also less the loop's.
    [[gnu::noinline]] values of_calls(values v, std::uint64_t n) const
    {
      for (int i = 0; i < count; ++i)
        v[i] = v[i] > Overhead[i] ? v[i] - Overhead[i] : 0;
      v[instructions] = v[instructions] > LoopOverhead * n ? v[instructions] - LoopOverhead * n : 0;
      return v;
    }

  private:
    counters()
    {
      // Busy for 0.2 s first: under a powersave governor the core is still raising its clock when the process
      // starts, and the first row (a table's baseline) would read up to 4 times slow.
      for (const auto until{std::chrono::steady_clock::now() + std::chrono::milliseconds{200}};
           std::chrono::steady_clock::now() < until;)
        ;
      Ok        = open(PERF_COUNT_HW_INSTRUCTIONS, 0) && open(PERF_COUNT_HW_REF_CPU_CYCLES, 1);
      RefCycles = Ok;
      if (!Ok && Fd[0] != -1)
        Ok = open(PERF_COUNT_HW_CPU_CYCLES, 1);
      Ok = Ok && open(PERF_COUNT_HW_BRANCH_INSTRUCTIONS, 2) && open(PERF_COUNT_HW_BRANCH_MISSES, 3);
      if (Ok)
        calibrate();
    }

    bool open(std::uint64_t event, int i)
    {
      perf_event_attr a{};
      a.type           = PERF_TYPE_HARDWARE;
      a.size           = sizeof a;
      a.config         = event;
      a.disabled       = i == 0;
      a.exclude_kernel = 1;
      a.exclude_hv     = 1;
      a.read_format    = PERF_FORMAT_GROUP;
      Fd[i]            = static_cast<int>(syscall(SYS_perf_event_open, &a, 0, -1, i == 0 ? -1 : Fd[0], 0));
      return Fd[i] != -1;
    }

    static std::uint32_t mix(std::uint32_t x)
    {
      x ^= x << 13U;
      x ^= x >> 17U;
      x ^= x << 5U;
      return x;
    }

    // The cost of reading: the least of 100 measurements of what a run reads besides the calls, two clock reads.
    // The loop's instructions per call: a loop of one xorshift step against one of two (the compiler cannot
    // merge the steps), as nanobench calibrates it.
    void calibrate()
    {
      Overhead.fill(~std::uint64_t{0});
      for (int k = 0; k < 100; ++k)
      {
        begin();
        const auto t0{std::chrono::steady_clock::now()};
        const auto t1{std::chrono::steady_clock::now()};
        const auto v{end()};
        do_not_optimize(t0);
        do_not_optimize(t1);
        for (int i = 0; i < count; ++i)
          Overhead[i] = std::min(Overhead[i], v[i]);
      }
      const std::uint64_t n{100'000 + (std::random_device{}() & 3U)};
      std::uint32_t       x{1234567};
      std::uint64_t       k{n};
      begin();
      while (k-- > 0)
        x = mix(x);
      const std::uint64_t one{of_calls(end(), 0)[instructions]};
      do_not_optimize(x);
      k = n;
      begin();
      while (k-- > 0)
      {
        x = mix(x);
        x = mix(x);
      }
      const std::uint64_t two{of_calls(end(), 0)[instructions]};
      do_not_optimize(x);
      LoopOverhead = 2 * one > two ? (2 * one - two + n / 2) / n : 0;
    }

    std::array<int, count> Fd{-1, -1, -1, -1};
    values                 Overhead{};
    std::uint64_t          LoopOverhead{0};
    bool                   Ok{false};
    bool                   RefCycles{false};
  };

  // The medians per call of the last run.
  struct result
  {
    double ns_per_op{0}, instr_per_op{0}, cyc_per_op{0};
  };

  // One table: a header, then a row per run. The first row is the baseline of the `relative` column.
  class table
  {
  public:
    // out may be null: the rows are then only measured (result()).
    table(std::ostream* out, std::string title, std::uint64_t min_epoch_iterations = 1)
      : Out(out), Title(std::move(title)), MinIters(std::max<std::uint64_t>(min_epoch_iterations, 1))
    {}

    // Each call does n units of work: the columns are per unit.
    table& batch(double n)
    {
      Batch = n;
      return *this;
    }
    table& epochs(int n)
    {
      Epochs = n;
      return *this;
    }
    table& warmup(std::uint64_t n)
    {
      Warmup = n;
      return *this;
    }

    const bench::result& result() const { return Last; }

    // Out of line, as nanobench's is: f inlines into the loop, and reads what it captures through the closure.
    template <class F>
    [[gnu::noinline]] table& run(std::string_view name, F&& f)
    {
      auto& pc{counters::get()};
      start();
      while (std::uint64_t n{Next})
      {
        pc.begin();
        const auto t0{std::chrono::steady_clock::now()};
        while (n-- > 0)
          f();
        const auto t1{std::chrono::steady_clock::now()};
        const auto c{pc.end()};
        add(std::chrono::duration<double>(t1 - t0).count(), c);
      }
      finish(name);
      return *this;
    }

  private:
    struct column
    {
      const char* Title;
      int         Width, Precision;
      bool        Percent;
    };

    static constexpr double target{1e-3}; // seconds per epoch

    [[gnu::noinline]] void start()
    {
      for (auto* v : {&Sec, &Ins, &Cyc, &Bra, &Miss, &Iters})
        v->clear();
      Warming   = Warmup != 0;
      Measuring = false;
      TotalSec = TotalIters = 0;
      Next      = Warming ? Warmup : MinIters;
    }

    std::uint64_t best(double elapsed, double calls)
    {
      const double want{std::max(target / elapsed * calls, double(MinIters))};
      return static_cast<std::uint64_t>(want * (1.0 + 0.2 * std::uniform_real_distribution<double>{}(Engine)) + 0.5);
    }

    // One epoch of Next calls. A warmup epoch and the epochs that scale Next up to the target are not measured.
    [[gnu::noinline]] void add(double elapsed, counters::values raw)
    {
      const std::uint64_t n{Next};
      const bool          close{elapsed * 3 >= target * 2};
      if (Warming || (!Measuring && !close))
      {
        Measuring = Warming && close;
        Warming   = false;
        Next      = Measuring || elapsed * 10 >= target ? best(elapsed, double(n)) : n * 10;
        return;
      }
      Measuring = true;
      const auto   c{counters::get().of_calls(raw, n)};
      const double d{double(n)};
      // the loop's branch per call, and one miss for its exit
      const double b{c[counters::branches] > n + 1 ? double(c[counters::branches] - (n + 1)) : 0.0};
      const double m{std::max(std::min(double(c[counters::branch_misses]), b) - 1.0, 1.0)};
      Sec.push_back(elapsed / d);
      Ins.push_back(double(c[counters::instructions]) / d);
      Cyc.push_back(double(c[counters::cycles]) / d);
      Bra.push_back(b / d);
      Miss.push_back(m / d);
      Iters.push_back(d);
      TotalSec   += elapsed;
      TotalIters += d;
      Next        = static_cast<int>(Sec.size()) < Epochs ? best(TotalSec, TotalIters) : 0;
    }

    // The medians of the run, and its row.
    [[gnu::noinline]] void finish(std::string_view name)
    {
      const double med{median(Sec)};
      if (Baseline == 0)
        Baseline = med;
      Last = {med * 1e9 / Batch, median(Ins) / Batch, median(Cyc) / Batch};
      if (Out == nullptr)
        return;
      const bool counted{counters::get().ok()};
      const auto cols{columns(counted)};
      if (!HeaderDone)
      {
        HeaderDone = true;
        *Out << '\n';
        for (const auto& col : cols)
          *Out << '|' << pad(col.Title, col.Width - 2) << ' ';
        *Out << "| " << Title << '\n';
        for (const auto& col : cols)
          *Out << '|' << std::string(static_cast<std::size_t>(col.Width - 2), '-') << ':';
        *Out << "|:" << std::string(Title.size() + 1, '-') << '\n';
      }
      std::vector<double> err{Sec};
      for (auto& x : err)
        x = std::abs((x - med) / x);
      double total{0};
      for (std::size_t i = 0; i < Sec.size(); ++i)
        total += Sec[i] * Iters[i];
      std::vector<double> v{med <= 0 ? 0.0 : Baseline / med * 100.0, med * 1e9 / Batch, med <= 0 ? 0.0 : Batch / med,
                            median(err) * 100.0};
      if (counted)
      {
        // a call with no branch to miss (under 0.005 per unit, the column's 0.00) has none: the clock reads
        // sometimes take a branch more than calibrated, and a miss over that branch would read 100 %
        const double i{median(Ins)}, y{median(Cyc)}, b{median(Bra)};
        v.insert(v.end(), {i / Batch, y / Batch, y <= 0 ? 0.0 : i / y, b / Batch,
                           b / Batch >= 0.005 ? 100.0 * median(Miss) / b : 0.0});
      }
      v.push_back(total);
      for (std::size_t k = 0; k < cols.size(); ++k)
        *Out << '|' << number(v[k], cols[k].Width - 2 - (cols[k].Percent ? 1 : 0), cols[k].Precision)
             << (cols[k].Percent ? "% " : " ");
      *Out << "| `" << name << "`\n";
    }

    static std::vector<column> columns(bool counted)
    {
      std::vector<column> c{{"relative", 11, 1, true}, {"ns/op", 22, 2, false}, {"op/s", 22, 2, false},
                            {"err%", 10, 1, true}};
      if (counted)
        c.insert(c.end(), {{"instr/op", 18, 2, false}, {"cyc/op", 18, 2, false}, {"IPC", 9, 3, false},
                           {"bra/op", 17, 2, false}, {"miss%", 10, 1, true}});
      c.push_back({"total", 12, 2, false});
      return c;
    }

    static double median(std::vector<double> v)
    {
      if (v.empty())
        return 0;
      std::sort(v.begin(), v.end());
      const std::size_t m{v.size() / 2};
      return v.size() % 2 == 1 ? v[m] : (v[m - 1] + v[m]) / 2;
    }

    static std::string pad(std::string_view s, int width)
    {
      return std::string(static_cast<std::size_t>(std::max(0, width - static_cast<int>(s.size()))), ' ')
           + std::string(s);
    }

    // Fixed point with thousands separators, right-aligned: 3,396,794,738.96.
    static std::string number(double x, int width, int precision)
    {
      char buf[64];
      std::snprintf(buf, sizeof buf, "%.*f", precision, x);
      std::string       s{buf};
      const std::size_t sign{s[0] == '-' ? 1u : 0u};
      std::size_t       dot{s.find('.')};
      if (dot == std::string::npos)
        dot = s.size();
      for (std::size_t k = dot; k > sign + 3; k -= 3)
        s.insert(k - 3, 1, ',');
      return pad(s, width);
    }

    std::ostream*       Out;
    std::string         Title;
    std::uint64_t       MinIters;
    double              Batch{1};
    int                 Epochs{11};
    std::uint64_t       Warmup{0};
    double              Baseline{0};
    bool                HeaderDone{false};
    bench::result       Last{};
    std::mt19937_64     Engine{std::random_device{}()};
    std::vector<double> Sec, Ins, Cyc, Bra, Miss, Iters;
    bool                Warming{false}, Measuring{false};
    double              TotalSec{0}, TotalIters{0};
    std::uint64_t       Next{0};
  };
} // namespace bench

#endif // LIBQ_TESTS_BENCH_HARNESS_HPP

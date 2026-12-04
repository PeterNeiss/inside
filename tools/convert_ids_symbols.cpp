// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Every unit, kind and origin tag of the catalog with the text a key spells it by ("unit si::metre m"), the table
// tools/convert_ids.py reads:
//   g++-16 -std=c++26 -freflection -I include tools/convert_ids_symbols.cpp -o symtab && ./symtab > symtab.txt
#include <q/units.hpp>
#include <q/units/constants.hpp>
#include <cstdio>

template <std::meta::info Ns>
void dump()
{
  template for (constexpr std::meta::info m :
                std::define_static_array(std::meta::members_of(Ns, std::meta::access_context::current())))
  {
    if constexpr (std::meta::is_variable(m) && std::meta::has_identifier(m))
    {
      constexpr std::meta::info t{std::meta::remove_cvref(std::meta::type_of(m))};
      constexpr std::string_view ns{std::meta::identifier_of(Ns)};
      constexpr std::string_view id{std::meta::identifier_of(m)};
      if constexpr (std::meta::has_template_arguments(t))
      {
        constexpr std::meta::info of{std::meta::template_of(t)};
        if constexpr (of == ^^q::unit_t)
        {
          constexpr q::unit_value u{std::meta::extract<q::unit_value>(std::meta::template_arguments_of(t)[0])};
          constexpr auto n{q::detail::quantity_name_for(q::reference_of(u), &q::origin_def::none, false)};
          if constexpr (n.Ok)
            std::printf("unit %.*s%s%.*s %s\n", int(ns.size()), ns.data(), "::", int(id.size()), id.data(), n.Name.Unit.Text);
        }
        else if constexpr (of == ^^q::kind_t)
        {
          constexpr q::kind_ref k{std::meta::extract<q::kind_ref>(std::meta::template_arguments_of(t)[0])};
          std::printf("kind %.*s::%.*s %.*s\n", int(ns.size()), ns.data(), int(id.size()), id.data(), int(k->Name.size()), k->Name.data());
        }
        else if constexpr (of == ^^q::origin_t)
        {
          constexpr q::origin_ref o{std::meta::extract<q::origin_ref>(std::meta::template_arguments_of(t)[0])};
          std::printf("origin %.*s::%.*s %.*s\n", int(ns.size()), ns.data(), int(id.size()), id.data(), int(o->Name.size()), o->Name.data());
        }
      }
    }
  }
}
int main()
{
  dump<^^q>(); dump<^^q::si>(); dump<^^q::isq>(); dump<^^q::international>();
  dump<^^q::si2019>(); dump<^^q::codata2022>();
}

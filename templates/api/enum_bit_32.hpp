{% include 'copyright' %}

#pragma once

{% include 'fmt_includes' %}

#include <magic_enum/magic_enum.hpp>
#include <magic_enum/magic_enum_flags.hpp>
#include <magic_enum/magic_enum_format.hpp>

{% include 'std_includes' %}
#include <cstdint>
#include <cstdlib>

{% include 'namespace_begin' %}

//! {{ comment }}
enum class {{ name }} : uint32_t {  // NOLINT(performance-enum-size)
  UNDEFINED = 0,
{%- for value in values %}
  {{ value.enum_value }} = {{ "{:#x}".format((1).__lshift__(value.position)) }},{{ '  //!< {}'.format(value.comment) if value.comment|length > 0 else '' }}
{%- endfor %}
};

{% include 'namespace_end' %}

template <>
struct magic_enum::customize::enum_range<{{ namespaces | join('::') }}::{{ name }}> {
  static constexpr bool is_flags = true;
};

template <>
struct fmt::formatter<{{ namespaces | join('::') }}::{{ name }}> {
  constexpr auto parse(format_parse_context &context) {
    return std::begin(context);
  }
  auto format(
      {{ namespaces | join('::') }}::{{ name }} const& value,
      format_context& context) const {
    using namespace std::literals;
    return fmt::format_to(context.out(), "{}"sv, magic_enum::enum_flags_name(value));
  }
};

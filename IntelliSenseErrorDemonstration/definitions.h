#include <algorithm>
#include <array>
#include <optional>
#include <string>

// Enum to map to type.
enum EnumType
{
    TYPE_1,
    TYPE_2,
    TYPE_3,
    TYPE_4,
};

// Helper concept
template <EnumType enum_value, std::array Array>
concept BelongsTo = std::find(std::begin(Array), std::end(Array), enum_value) != std::end(Array);

// Mapping definitions
static constexpr auto LIST_OF_INT_TYPES = std::array{TYPE_1, TYPE_2};
static constexpr auto LIST_OF_STRING_TYPES = std::array{TYPE_3};
// TYPE_4 is left unattended intentially to demonstrate void case.

// Helper struct to map enum to type.
struct Constraints
{
  template <EnumType enum_value, typename E = void>
  struct TypeOf {
    using type = void;
  };
  // Specialization for type.
  template <EnumType enum_value>
  struct TypeOf<enum_value, typename std::enable_if<BelongsTo<enum_value, LIST_OF_INT_TYPES>>::type> {
    using type = int;
  };
  template <EnumType enum_value>
  struct TypeOf<enum_value, typename std::enable_if<BelongsTo<enum_value, LIST_OF_STRING_TYPES>>::type> {
    using type = std::string;
  };
};

// Function
template <EnumType enum_value>
decltype(auto) foo() {
    // Type of this value should be determined as instantiation happens.
    std::optional<typename Constraints::template TypeOf<enum_value>::type> result;
    
    return result;
}

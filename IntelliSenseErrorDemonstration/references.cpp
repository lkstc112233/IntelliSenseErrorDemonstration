#include "definitions.h"

void bar()
{
    auto foo_1 = foo<TYPE_1>();
    auto foo_2 = foo<TYPE_2>();
    auto foo_3 = foo<TYPE_3>();
    // vvv This should not compile - std::optional<void> should be erroring out.
    // auto foo_4 = foo<TYPE_4>();

    static_assert(std::is_same_v<decltype(foo_1), std::optional<int>>);
    static_assert(std::is_same_v<decltype(foo_2), std::optional<int>>);
    static_assert(std::is_same_v<decltype(foo_3), std::optional<std::string>>);
    // static_assert(std::is_same_v<decltype(foo_4), std::optional<void>>);
}

int main() {
    return 0;
}

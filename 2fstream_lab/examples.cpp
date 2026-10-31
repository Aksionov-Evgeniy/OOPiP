#include <iostream>
#include <fmt/core.h>
#include <fmt/format.h>
using namespace fmt::literals;
int main() {
    std::string text = "Текст";
    int num = 2008;

    fmt::print("|{text:<20}|{num:>20}|\n", "text"_a = text, "num"_a = num);
    fmt::print("|{:>20}|{:<20}|\n", "Text", 2008);
}
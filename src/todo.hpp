#pragma once
#include <optional>
#include <string>
enum class todo_types {
    TODO,
    ROUTINE,
    EVENT,
    DEADLINE
};
struct todo {
    int urgency;
    std::string name;
    todo_types type;
    std::optional<std::string> date;
};

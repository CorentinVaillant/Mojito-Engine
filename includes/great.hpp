#pragma once

#include <print>


auto great() {
    std::print("Hello world ! From cpp {}.", __cplusplus);
}
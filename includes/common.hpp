#pragma once

#define EXPLICIT_COPY(class_name)                                              \
  class_name(const class_name&) = default;                                     \
  auto operator=(const class_name&)->class_name& = default;

#define EXPLICIT_MOVE(class_name)                                              \
  class_name(class_name&&) = default;                                          \
  auto operator=(class_name&&) -> class_name& = default;

#define NO_COPY(class_name)                                                    \
  class_name(const class_name&) = delete;                                      \
  auto operator=(const class_name&) -> class_name& = delete;

#define NO_MOVE(class_name)                                                    \
  class_name(class_name&&) = delete;                                           \
  auto operator=(class_name&&) -> class_name&= default;
#include <initializer_list>

namespace mjt {

///@brief A wrapper for supported flags enums
///@anchor EnumFlagsWrapper
///@tparam Flag : The inner combined flags bits
///@tparam FlagBit : The type of the flags bits to add to the wrapper
///@tparam DefaultVal : The default value of the inner value, defaulted to 0x0u
template <typename Flag, typename FlagBit,
          Flag DefaultVal = static_cast<Flag>(0x0u)>
struct EnumFlagsWrapper {
  ///@brief the inner value of the wrapper
  Flag flags = DefaultVal;

  ///@fn EnumFlagsWrapper(const std::initializer_list<FlagBit> &flags_in)
  ///@brief Use this constructor to initialize the struct with a collection of
  /// FlagBit.
  constexpr EnumFlagsWrapper(const std::initializer_list<FlagBit>& flags_in) {
    for (auto flag : flags_in) { flags |= static_cast<Flag>(flag); }
  }

  ///@fn EnumFlagsWrapper(FlagBit flag)
  ///@brief Use this constructor to initialize the struct with a FlagBit.
  constexpr EnumFlagsWrapper(FlagBit flag) : flags(static_cast<Flag>(flag)) {}

  ///@fn EnumFlagsWrapper(Flag flag)
  ///@brief Constructor from the wrapping type
  constexpr EnumFlagsWrapper(Flag flag) : flags(flag) {}

  ///@fn operator|=(FlagBit bit) -> EnumFlagsWrapper &
  ///@brief use this operator to add a flag bit to the flags.
  constexpr auto operator|=(FlagBit bit) -> EnumFlagsWrapper& {
    flags |= static_cast<Flag>(bit);
    return *this;
  }

  ///@fn operator|=(EnumFlagsWrapper flags) -> EnumFlagsWrapper &
  ///@brief use this operator to add a collection of flag bits to the flags.
  constexpr auto operator|=(EnumFlagsWrapper flags) -> EnumFlagsWrapper& {
    flags.flags |= flags.flags;
    return *this;
  }

  ///@fn operator|(FlagBit bit) -> EnumFlagsWrapper
  ///@brief use this operator to add a flag bit to the flags.
  constexpr auto operator|(FlagBit bit) -> EnumFlagsWrapper {
    return {flags | static_cast<Flag>(bit)};
  }

  ///@fn operator|(EnumFlagsWrapper flags) -> EnumFlagsWrapper
  ///@brief use this operator to add a collection of flag bits to the flags.
  constexpr auto operator|(EnumFlagsWrapper flags) -> EnumFlagsWrapper {
    return {flags | flags.flags};
  }

  ///@fn in(FlagBit bit) -> bool
  ///@brief use this method to see if a flag bit is in the flag bits collection.
  constexpr auto in(FlagBit bit) -> bool { return (bit & flags) != 0x0; }

  ///@fn include(EnumFlagsWrapper other) -> bool
  ///@brief use this method to see if a collection of flag bits is in the flag
  /// bits collection.
  constexpr auto include(EnumFlagsWrapper other) -> bool {
    return (flags & other.flags) != 0x0;
  }

  ///@fn operator Flag()
  ///@brief Use this operator to convert the wrapper to the wrapping type
  constexpr operator Flag() const { return flags; }
};

} // namespace mjt

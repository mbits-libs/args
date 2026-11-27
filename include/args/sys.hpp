// Copyright (c) 2018 midnightBITS
// This code is licensed under MIT license (see LICENSE for details)

#pragma once

#include <args/api.hpp>
#include <cstddef>
#include <optional>
#include <string>

namespace args {
	class parser;

	// Ends the program; std::exit by default. A replacement must not return:
	// it may throw instead (e.g. an embedded interpreter turning the code
	// into its own exit request).
	using exit_function = void (*)(int);

	// Shows the help of the parser; the default writes it to stdout, at the
	// width of the terminal, unless the width is given. args::exit(0)
	// follows.
	using help_function = void (*)(parser const&,
	                               std::optional<size_t> maybe_width);

	// Reports an error in the arguments; the default writes the usage and
	// the message to stderr, at the width of the terminal, unless the width
	// is given. args::exit(2) follows.
	using error_function = void (*)(parser const&,
	                                std::string const& msg,
	                                std::optional<size_t> maybe_width);

	// Each set_*() replaces the hook for every parser and returns the
	// previous one; nullptr brings the default back.
	LIBARGS_API exit_function set_exit(exit_function);
	LIBARGS_API help_function set_help(help_function);
	LIBARGS_API error_function set_error(error_function);

	[[noreturn]] LIBARGS_API void exit(int code);
	LIBARGS_API void show_help(parser const&,
	                           std::optional<size_t> maybe_width);
	LIBARGS_API void show_error(parser const&,
	                            std::string const& msg,
	                            std::optional<size_t> maybe_width);
}  // namespace args

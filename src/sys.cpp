// Copyright (c) 2018 midnightBITS
// This code is licensed under MIT license (see LICENSE for details)

#include <args/parser.hpp>
#include <args/printer.hpp>
#include <args/sys.hpp>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <utility>

namespace args {
	namespace {
		[[noreturn]] void std_exit(int code) { std::exit(code); }

		void print(FILE* out, std::string const& text) {
			if (!text.empty()) fwrite(text.data(), 1, text.size(), out);
		}

		void print_help(parser const& p, std::optional<size_t> maybe_width) {
			print(stdout,
			      p.help_text(maybe_width.value_or(file_printer{stdout}.width())));
		}

		void print_error(parser const& p,
		                 std::string const& msg,
		                 std::optional<size_t> maybe_width) {
			auto const width =
			    maybe_width.value_or(file_printer{stderr}.width());
			print(stderr, p.usage_text(width));
			print(stderr, p.error_text(msg, width));
		}

		exit_function exit__ = std_exit;
		help_function help__ = print_help;
		error_function error__ = print_error;

		template <typename Function>
		Function replace(Function& hook, Function next, Function fallback) {
			std::swap(hook, next);
			if (!hook) hook = fallback;
			return next;
		}
	}  // namespace

	exit_function set_exit(exit_function next) {
		return replace(exit__, next, std_exit);
	}

	help_function set_help(help_function next) {
		return replace(help__, next, print_help);
	}

	error_function set_error(error_function next) {
		return replace(error__, next, print_error);
	}

	[[noreturn]] void exit(int code) {
		exit__(code);
		std::terminate();
	}

	void show_help(parser const& p, std::optional<size_t> maybe_width) {
		help__(p, maybe_width);
	}

	void show_error(parser const& p,
	                std::string const& msg,
	                std::optional<size_t> maybe_width) {
		error__(p, msg, maybe_width);
	}
}  // namespace args

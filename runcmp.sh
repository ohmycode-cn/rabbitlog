#!/bin/bash

###############################################################################
# Bash Shell Code Style Guidelines For Project:doc/guidelines/bash.md
# Author  : ohmycode-cn
# Email   : ohcode@163.com
# Date    : 2026 - 12 - 01
# LICENSE : GPL3.0
# Bash std: bash 5.0 plus
# File Introduction:
# - A script used for compiling and testing.
# - Two modes are supported: Mcmp (compile mode) and Mtest (test mode).
# - Supported flags: --Mcmp, --Mtest, --static, --ioflog, --dis-ansi.
###############################################################################

###############################################################################
# __START:
# Initialization resource and shell environment guard

if [[ "${0}" != "${BASH_SOURCE[0]}" ]]; then
	echo -e "PANIC: Usage 'bash runcmp.sh [--param] <choose>'"
	return 1 >/dev/null
fi

__SHARED__="$(pwd)/srs/shared.sh"
readonly __SHARED__

if [[ "${1}" == "--dis-ansi" ]]; then
	# shellcheck disable=SC1090
	source "${__SHARED__}" "ok"
	echo -e "INFO : ANSI disabled"
	shift
	echo -e "INFO : parameter one cleared"
else
	# shellcheck disable=SC1090
	source "${__SHARED__}" "no"
fi

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition Immutable Area

__UNIT_TEST_MODE__="unit_test"
__NORMAL_MODE__="normal"
readonly __UNIT_TEST_MODE__
readonly __NORMAL_MODE__

__FALSE__="0"
__TRUE__="1"
readonly __FALSE__
readonly __TRUE__

# Project include and src root

__INC__="rbb/inc"
__SRC__="rbb/src"
readonly __INC__
readonly __SRC__

# Project test include and root

__TEST_INC__="test/${__INC__}"
__TEST_SRC__="test/${__SRC__}"
readonly __TEST_INC__
readonly __TEST_SRC__

# Project test api framework and interface api/ ife/

__TEST_API__="test/rbb/api"
__TEST_IFE__="test/rbb/ife"
readonly __TEST_API__
readonly __TEST_IFE__

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition mutable Area

__COMPILE_MODE__="${__UNIT_TEST_MODE__}"
__STATIC__="${__FALSE__}"
__IOFLOG__="${__FALSE__}"

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Definition Function Area

# Description: Parse command-line flags and set the mutable compile
#   configuration. Flags are consumed left to right.
# Args:
#   --Mcmp   - Select normal compile mode
#   --Mtest  - Select unit-test compile mode (default)
#   --static - Enable static linking
#   --ioflog - Enable log tracking
# Returns:
#   0 on success, 1 on unknown parameter
function _parser_() {
	fmt_info "Parsing in progress"
	while (($# > 0)); do
		case "${1}" in
		--Mcmp)
			shift
			__COMPILE_MODE__="${__NORMAL_MODE__}"
			;;
		--Mtest)
			shift
			;;
		--static)
			shift
			__STATIC__="${__TRUE__}"
			;;
		--ioflog)
			shift
			__IOFLOG__="${__TRUE__}"
			;;
		*)
			fmt_panic "Unknown parameter '${1}'"
			return 1
			;;
		esac
	done
	fmt_done "Parsing completed"
	fmt_info "Compile mode: ${__COMPILE_MODE__}"
	fmt_info "Static  link: ${__STATIC__}"
	fmt_info "Log    track: ${__IOFLOG__}"
	return 0
}

# Description: Execute the compile stage of the build pipeline; currently
#   a placeholder that emits a progress line only.
# Args:
#   None
# Returns:
#   0 always
function _cmpbin_() {
	fmt_info "Compiling"
}

# Description: Script entry point; parse flags and run the compile stage.
# Args:
#   $@ - Command-line flags forwarded to _parser_
# Returns:
#   0 always
function _main_() {
	fmt_info "Running main"
	_parser_ "${@}"
	_cmpbin_
}

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Execute and constant return zero

_main_ "${@}"

exit 0 # constant return 0.

# __ENDOF;
###############################################################################

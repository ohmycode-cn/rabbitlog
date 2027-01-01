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
# - Supported flags: --Mcmp, --Mtest, --static, --ioflog, --init, --rebuild,
#   --std, --windows, --win, --help, --dis-ansi.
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

__PROJECT__="$(pwd)"
readonly __PROJECT__

__HELP_FILE__="${__PROJECT__}/.lib/help/runcmp.sh.txt"
readonly __HELP_FILE__

__CFG__="${__PROJECT__}/.cfg"
readonly __CFG__

__BIN__="${__PROJECT__}/bin/rabbitlog"
readonly __BIN__

__BUILD__="${__PROJECT__}/build"
readonly __BUILD__

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition mutable Area

__COMPILE_MODE__="${__UNIT_TEST_MODE__}"
__STATIC__="${__FALSE__}"
__IOFLOG__="${__FALSE__}"
__REBUILD__="${__FALSE__}"
__CLEAN__="${__FALSE__}"
__HELP_ON__="${__FALSE__}"
__COMPILE_FLAG__="${__TRUE__}"
__WINDOWS__="${__FALSE__}"

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Definition Function Area

# Description: Print the usage method and precautions from the help document
#   (.lib/help/runcmp.sh.txt).
# Args:
#   None
# Returns:
#   0 always
function _help_() {
	echo -e "$(cat "${__HELP_FILE__}")"
	return 0
}

function _init_env_() {
	fmt_info "Initializing development environment ......"
	local ini="${__CFG__}/env.ini"
	while IFS= read -r line || [ -n "$line" ]; do
		[ -z "$line" ] && continue
		case "$line" in \#*) continue ;; esac
		case "${line}" in
		\[*\])
			section="${line#'['}"
			section="${section%']'}"
			continue
			;;
		esac
		path="${__PROJECT__}/${line}"
		if [ ! -e "$path" ]; then
			fmt_panic "Missing target: [$section] $line"
			__COMPILE_FLAG__="${__FALSE__}"
			return 1
		elif [ -f "$path" ]; then
			fmt_info "[$section.....] $line"
		elif [ -d "$path" ]; then
			fmt_info "[$section] $line"
		else
			fmt_info "[$section] $line"
		fi
	done <"$ini"
	return 0
}

function _init_() {
	fmt_info "Running initialization"
	while (($# > 0)); do
		case "${1}" in
		envr)
			shift
			_init_env_
			return "${?}"
			;;
		*)
			fmt_panic "Unknown optional parameter command '${1}'"
			__COMPILE_FLAG__="${__FALSE__}"
			return 1
			;;
		esac
	done
	return 1
}

# Description: Parse command-line flags and set the mutable compile
#   configuration. Flags are consumed left to right.
# Args:
#   --help      - Print usage and precautions, then finish successfully
#   --Mcmp      - Select normal compile mode
#   --Mtest     - Select unit-test compile mode (default)
#   --static    - Enable static linking
#   --ioflog    - Enable log tracking
#   --init <cmd>  - Run an initialization command (envr)
#   --rebuild   - Skip configure and run the build stage only
#   --std <cmd> - Build maintenance: clean (--clean-first), rmall (wipe build/)
#   --windows, --win
#               - Export CMAKE_GENERATOR=Ninja for a Windows Git Bash build
#                 environment; requires ninja in PATH
# Returns:
#   0 on success, 1 on unknown parameter
function _parser_() {
	fmt_info "Parsing in progress"
	local cmp_mode_="unit test mode"
	while (($# > 0)); do
		case "${1}" in
		--help)
			shift
			_help_
			__HELP_ON__="${__TRUE__}"
			return 0
			;;
		--Mcmp)
			shift
			cmp_mode_="normal mode"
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
		--init)
			if (($# >= 2)) && [[ "${2}" != -* ]]; then
				shift
				while (($# > 0)); do
					if ! _init_ "${1}"; then
						return 1
					fi
					shift
				done
			else
				fmt_error "'--init ?' Provide at least one optional parameter after the parameter"
				__COMPILE_FLAG__="${__FALSE__}"
				return 1
			fi
			;;
		--rebuild)
			shift
			__REBUILD__="${__TRUE__}"
			;;
		--std)
			if (($# < 2)) || [[ "${2}" == -* ]]; then
				fmt_error "'--std ?' Provide at least one optional parameter after the parameter"
				__COMPILE_FLAG__="${__FALSE__}"
				return 1
			fi
			shift
			while (($# > 0)) && [[ "${1}" != -* ]]; do
				case "${1}" in
				clean)
					shift
					__CLEAN__="${__TRUE__}"
					;;
				rmall)
					shift
					rm -rf "${__BUILD__}"
					__CLEAN__="${__FALSE__}"
					;;
				*)
					fmt_panic "Unknown optional parameter command '${1}'"
					__COMPILE_FLAG__="${__FALSE__}"
					return 1
					;;
				esac
			done
			;;
		--windows | --win)
			shift
			fmt_info "Enable windows git bash env export"
			__WINDOWS__="${__TRUE__}"
			;;
		*)
			fmt_panic "Unknown parameter '${1}'"
			__COMPILE_FLAG__="${__FALSE__}"
			return 1
			;;
		esac
	done
	fmt_done "Parsing completed"
	fmt_info "Flag value 1 represents true, 0 represents false"
	fmt_info "Compile mode: ${cmp_mode_}"
	fmt_info "Static  link: ${__STATIC__}"
	fmt_info "Log    track: ${__IOFLOG__}"
	return 0
}

# Description: Export the Windows Git Bash CMake generator environment when
#   Windows mode is enabled.
# Args:
#   None
# Returns:
#   0 when Windows mode is disabled or the environment is prepared; 1 when
#   ninja is unavailable in PATH
function _winset_() {
	if [[ "${__WINDOWS__}" != "${__TRUE__}" ]]; then
		return 0
	fi
	if ! command -v ninja >/dev/null 2>&1; then
		fmt_panic "Ninja not found in PATH"
		return 1
	fi
	export CMAKE_GENERATOR=Ninja
	return 0
}

# Description: Configure and build the project into the build/ directory,
#   then execute the produced binary. All artifacts stay under build/.
# Args:
#   None
# Returns:
#   0 on success, 1 on gate, configure, or build failure
function _cmpbin_() {
	fmt_info "Compiling"

	local macro_unit_test="-DUNIT_TEST_MODE=OFF"
	local ret

	if [[ "${__COMPILE_MODE__}" == "${__UNIT_TEST_MODE__}" ]]; then
		macro_unit_test="-DUNIT_TEST_MODE=ON"
	fi

	if [[ "${__FALSE__}" == "${__COMPILE_FLAG__}" ]]; then
		fmt_error "Not meeting the conditions for compilation"
		return 1
	fi

	if [[ "${__FALSE__}" == "${__REBUILD__}" ]]; then
		cmake -S "${__PROJECT__}" -B "${__BUILD__}" "${macro_unit_test}"
		ret="${?}"
		if [[ "${ret}" != "0" ]]; then
			fmt_panic "Failed to configure build tree"
			return 1
		fi
	fi

	if [[ "${__TRUE__}" == "${__CLEAN__}" ]]; then
		cmake --build "${__BUILD__}" --clean-first
	else
		cmake --build "${__BUILD__}"
	fi
	ret="${?}"

	if [[ "${ret}" != "0" ]]; then
		fmt_panic "Failed to build binary program"
		return 1
	fi

	fmt_done "Successfully built binary program"
	"${__BIN__}"
	fmt_info "Execution exit code ${?}"
}

# Description: Script entry point; parse flags and run the compile stage.
# Args:
#   $@ - Command-line flags forwarded to _parser_
# Returns:
#   0 on success or when help is shown, 1 when compilation is not possible
function _main_() {
	fmt_info "Running main"
	_parser_ "${@}"
	if [[ "${__FALSE__}" == "${__COMPILE_FLAG__}" ]]; then
		fmt_panic "Not meeting the conditions for compilation, run 'bash runcmp.sh --help' for usage"
		return 1
	fi
	if [[ "${__TRUE__}" == "${__HELP_ON__}" ]]; then
		return 0
	fi
	if ! _winset_; then
		return 1
	fi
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

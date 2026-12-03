#!/bin/bash

###############################################################################
# Bash Shell Code Style Guidelines For Project:doc/guidelines/bash.md
# Author  : ohmycode-cn
# Email   : ohcode@163.com
# Date    : 2026 - 12 - 03
# LICENSE : GPL3.0
# Bash std: bash 5.0 plus
# File Introduction:
# - A scaffolding script that creates C++ header/source file pairs.
# - Creates empty .hpp/.cpp pairs under rbb/ or test/rbb/ from --path and
#   --file; file content initialization is handled separately.
# - Supported flags: --help, --path, --file, --root, --nosrc, --noinc, --dis-ansi.
###############################################################################

###############################################################################
# __START:
# Initialization resource and shell environment guard

if [[ "${0}" != "${BASH_SOURCE[0]}" ]]; then
	echo -e "PANIC: Usage 'bash mkfile.sh [--param] <choose>'"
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

__ROOT_DEFAULT__="rbb"
__ROOT_TEST__="test/rbb"
readonly __ROOT_DEFAULT__
readonly __ROOT_TEST__

__PREFIX_NORMAL__="rbb"
__PREFIX_TEST__="rbb_test"
readonly __PREFIX_NORMAL__
readonly __PREFIX_TEST__

__SUF_HPP__=".hpp"
__SUF_CPP__=".cpp"
readonly __SUF_HPP__
readonly __SUF_CPP__

__INC__="inc"
__SRC__="src"
readonly __INC__
readonly __SRC__

__PROJECT__="$(pwd)"
readonly __PROJECT__

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition mutable Area

__ROOT__="${__ROOT_DEFAULT__}"
__PREFIX__="${__PREFIX_NORMAL__}"
__SUBPATH__=""
__FILE_NAME__=""
__PATH_ON__="${__NO__}"
__NOSRC__="${__NO__}"
__NOINC__="${__NO__}"
__HELP_ON__="${__NO__}"
__MKFILE_FLAG__="${__OK__}"

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Definition Function Area

# Description: Print the usage method and precautions for all parameters.
# Args:
#   None
# Returns:
#   0 always
function _help_() {
	echo -e "Usage: bash mkfile.sh [flag] (options)"
	echo -e ""
	echo -e "Flags            Options                  Details"
	echo -e "--dis-ansi       -                        Disable all ANSI colors and print plain text"
	echo -e "                                          - Must be the first parameter"
	echo -e "--file           <name>                   Required. Bare base name without prefix or "
	echo -e "                                          - suffix (e.g. example)"
	echo -e "--help           -                        Show this help document"
	echo -e "--noinc          -                        Skip header file creation; only the .cpp"
	echo -e "                                          - is created"
	echo -e "--nosrc          -                        Skip source file creation; only the .hpp"
	echo -e "                                          - is created"
	echo -e "--path           [subpath]                Required. Create the pair in <root>/inc and"
	echo -e "                                          - <root>/src; [subpath] nests below"
	echo -e "--root           rbb|test                 Select the root (default: rbb); test"
	echo -e "                                          - enables the rbb_test_ prefix"
	echo -e ""
	echo -e "Example: bash mkfile.sh --path kernel --file api"
	echo -e ""
	echo -e "Output : rbb/inc/kernel/rbb_api.hpp"
	echo -e "         rbb/src/kernel/rbb_api.cpp"
	echo -e "Note   : rbb/inc/, rbb/src/ and [subpath] directories must exist manually;"
	echo -e "         the script never creates directories and never overwrites files"
	return 0
}

# Description: Parse command-line flags and set the mutable scaffolding
#   configuration. Flags are consumed left to right.
# Args:
#   --help        - Print usage and precautions, then finish successfully
#   --path [sub]  - Mark path mode; optional subdirectory under inc/ and src/
#   --file <name> - Set the bare base name of the pair
#   --root <root> - Select root token 'test' (test mode) or 'rbb' (default)
#   --nosrc     - Skip source file creation (no .cpp)
#   --noinc     - Skip header file creation (no .hpp)
# Returns:
#   0 on success, 1 on unknown parameter or missing required parameter
function _parser_() {
	fmt_info "Parsing in progress"
	while (($# > 0)); do
		case "${1}" in
		--help)
			shift
			_help_
			__HELP_ON__="${__OK__}"
			return 0
			;;
		--path)
			shift
			__PATH_ON__="${__OK__}"
			if (($# > 0)) && [[ "${1}" != -* ]]; then
				__SUBPATH__="${1}"
				shift
			fi
			;;
		--file)
			if (($# < 2)) || [[ "${2}" == -* ]]; then
				fmt_error "'--file ?' Provide a base name after the parameter"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			shift
			__FILE_NAME__="${1}"
			shift
			;;
		--root)
			if (($# < 2)) || [[ "${2}" == -* ]]; then
				fmt_error "'--root ?' Provide a root path after the parameter"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			shift
			case "${1}" in
			"test")
				shift
				__ROOT__="${__ROOT_TEST__}"
				__PREFIX__="${__PREFIX_TEST__}"
				;;
			"rbb")
				shift
				fmt_warn "Default directories are ${__ROOT_DEFAULT__}/${__INC__} and ${__ROOT_DEFAULT__}/${__SRC__}; repeated specification is unnecessary"
				;;
			*)
				fmt_panic "Unknown root '${1}', expected '${__ROOT_DEFAULT__}' or 'test'"
				__MKFILE_FLAG__="${__NO__}"
				return 1
				;;
			esac
			;;
		--nosrc)
			shift
			__NOSRC__="${__OK__}"
			fmt_warn "Source file creation is disabled; the .cpp file will be skipped"
			;;
		--noinc)
			shift
			__NOINC__="${__OK__}"
			fmt_warn "Header file creation is disabled; the .hpp file will be skipped"
			;;
		*)
			fmt_panic "Unknown parameter '${1}'"
			__MKFILE_FLAG__="${__NO__}"
			return 1
			;;
		esac
	done

	if [[ "${__NO__}" == "${__PATH_ON__}" ]]; then
		fmt_error "Missing required parameter '--path'"
		__MKFILE_FLAG__="${__NO__}"
		return 1
	fi
	if [[ -z "${__FILE_NAME__}" ]]; then
		fmt_error "Missing required parameter '--file'"
		__MKFILE_FLAG__="${__NO__}"
		return 1
	fi
	if [[ "${__OK__}" == "${__NOSRC__}" ]] && [[ "${__OK__}" == "${__NOINC__}" ]]; then
		fmt_error "'--nosrc' and '--noinc' together leave nothing to create"
		__MKFILE_FLAG__="${__NO__}"
		return 1
	fi

	local create_hpp_="yes"
	local create_cpp_="yes"
	if [[ "${__OK__}" == "${__NOINC__}" ]]; then
		create_hpp_="no"
	fi
	if [[ "${__OK__}" == "${__NOSRC__}" ]]; then
		create_cpp_="no"
	fi

	fmt_done "Parsing completed"
	fmt_info "Root  path: ${__ROOT__}"
	fmt_info "Prefix    : ${__PREFIX__}"
	fmt_info "Sub path  : ${__SUBPATH__}"
	fmt_info "File name : ${__FILE_NAME__}"
	fmt_info "Create hpp: ${create_hpp_}"
	fmt_info "Create cpp: ${create_cpp_}"
	return 0
}

# Description: Validate the scaffolding request and create the enabled empty
#   files (header and/or source; --nosrc and --noinc each skip one side).
#   Directories are never created and existing files are never overwritten.
# Args:
#   None
# Returns:
#   0 on success, 1 on validation or creation error
function _mkfile_() {
	if [[ "${__NO__}" == "${__NOINC__}" ]] && [[ "${__NO__}" == "${__NOSRC__}" ]]; then
		fmt_info "Creating file pair"
	elif [[ "${__NO__}" == "${__NOINC__}" ]]; then
		fmt_info "Creating header file"
	else
		fmt_info "Creating source file"
	fi

	local inc_dir_=""
	local src_dir_=""
	local hpp_file_=""
	local cpp_file_=""

	if [[ -z "${__FILE_NAME__}" ]] || [[ "${__FILE_NAME__}" == *[!A-Za-z0-9_]* ]]; then
		fmt_panic "Invalid file name '${__FILE_NAME__}': expected [A-Za-z0-9_]+ without prefix or suffix"
		return 1
	fi
	if [[ "${__FILE_NAME__}" == rbb_* ]]; then
		fmt_panic "Invalid file name '${__FILE_NAME__}': must not carry the '${__PREFIX_NORMAL__}_' prefix"
		return 1
	fi

	if [[ -n "${__SUBPATH__}" ]]; then
		if [[ "${__SUBPATH__}" == /* ]] || [[ "${__SUBPATH__}" == *..* ]] ||
			[[ "${__SUBPATH__}" == *//* ]] || [[ "${__SUBPATH__}" == */ ]] ||
			[[ "${__SUBPATH__}" == *[!A-Za-z0-9_/]* ]]; then
			fmt_panic "Invalid subpath '${__SUBPATH__}': expected relative segments of [A-Za-z0-9_]+"
			return 1
		fi
	fi

	inc_dir_="${__PROJECT__}/${__ROOT__}/${__INC__}"
	src_dir_="${__PROJECT__}/${__ROOT__}/${__SRC__}"
	if [[ -n "${__SUBPATH__}" ]]; then
		inc_dir_="${inc_dir_}/${__SUBPATH__}"
		src_dir_="${src_dir_}/${__SUBPATH__}"
	fi

	if [[ "${__NO__}" == "${__NOINC__}" ]]; then
		hpp_file_="${inc_dir_}/${__PREFIX__}_${__FILE_NAME__}${__SUF_HPP__}"
	fi
	if [[ "${__NO__}" == "${__NOSRC__}" ]]; then
		cpp_file_="${src_dir_}/${__PREFIX__}_${__FILE_NAME__}${__SUF_CPP__}"
	fi

	if [[ "${__NO__}" == "${__NOINC__}" ]]; then
		if [[ ! -d "${inc_dir_}" ]]; then
			fmt_panic "Missing target directory: ${inc_dir_}"
			return 1
		fi
		if [[ -e "${hpp_file_}" ]]; then
			fmt_panic "Target already exists: ${hpp_file_}"
			return 1
		fi
	fi
	if [[ "${__NO__}" == "${__NOSRC__}" ]]; then
		if [[ ! -d "${src_dir_}" ]]; then
			fmt_panic "Missing target directory: ${src_dir_}"
			return 1
		fi
		if [[ -e "${cpp_file_}" ]]; then
			fmt_panic "Target already exists: ${cpp_file_}"
			return 1
		fi
	fi

	if [[ "${__NO__}" == "${__NOINC__}" ]]; then
		: >"${hpp_file_}"
		fmt_done "Created ${hpp_file_}"
	fi
	if [[ "${__NO__}" == "${__NOSRC__}" ]]; then
		: >"${cpp_file_}"
		fmt_done "Created ${cpp_file_}"
	fi
	return 0
}

# Description: Script entry point; parse flags and create the file pair.
# Args:
#   $@ - Command-line flags forwarded to _parser_
# Returns:
#   0 on success, 1 on parse or creation failure
function _main_() {
	fmt_info "Running main"
	_parser_ "${@}"
	if [[ "${__NO__}" == "${__MKFILE_FLAG__}" ]]; then
		fmt_panic "Not meeting the conditions for file creation, run 'bash mkfile.sh --help' for usage"
		return 1
	fi
	if [[ "${__OK__}" == "${__HELP_ON__}" ]]; then
		return 0
	fi
	_mkfile_
}

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Execute and return the operation status

_main_ "${@}"

exit "${?}" # return the operation status.

# __ENDOF;
###############################################################################

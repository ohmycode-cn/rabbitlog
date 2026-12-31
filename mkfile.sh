#!/bin/bash

###############################################################################
# Bash Shell Code Style Guidelines For Project:doc/guidelines/bash.md
# Author  : ohmycode-cn
# Email   : ohcode@163.com
# Date    : 2026 - 12 - 03
# LICENSE : GPL3.0
# Bash std: bash 5.0 plus
# File Introduction:
# - A scaffolding script that creates C++ and C header/source files.
# - Creates .hpp/.cpp files under rbb/ or test/rbb/ from .cfg/cxx.ini.
# - Creates .h/.c files under test/rbb/c/{inc,src} from .cfg/c23.ini when
#   --cfile/--cf is used.
# - Supported flags: --help, --path, --file, --root, --nosrc, --noinc,
#   --namespace, --cfile, --cf, --dis-ansi.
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

__ROOT_TEST_FOR_C__="test/rbb/c"
__ROOT_TEST__="test/rbb"
__ROOT_DEFAULT__="rbb"

readonly __ROOT_TEST_FOR_C__
readonly __ROOT_DEFAULT__
readonly __ROOT_TEST__

__PREFIX_NORMAL__="rbb"
__PREFIX_TEST__="rbb_test"
__PREFIX_C__="crt"
readonly __PREFIX_NORMAL__
readonly __PREFIX_TEST__
readonly __PREFIX_C__

__SUF_HPP__=".hpp"
__SUF_CPP__=".cpp"
__SUF_H__=".h"
__SUF_C__=".c"
readonly __SUF_HPP__
readonly __SUF_CPP__
readonly __SUF_H__
readonly __SUF_C__

__INC__="inc"
__SRC__="src"
__API__="api"
readonly __INC__
readonly __SRC__
readonly __API__

__PROJECT__="$(pwd)"
readonly __PROJECT__

__HELP_FILE__="${__PROJECT__}/.lib/help/mkfile.sh.txt"
readonly __HELP_FILE__

__TPL_FILE_FOR_C__="${__PROJECT__}/.cfg/c23.ini"
__TPL_FILE__="${__PROJECT__}/.cfg/cxx.ini"
readonly __TPL_FILE_FOR_C__
readonly __TPL_FILE__

__AUTHOR_INI__="${__PROJECT__}/author.ini"
readonly __AUTHOR_INI__

__PROJECT_INI__="${__PROJECT__}/.project.ini"
readonly __PROJECT_INI__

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
__ROOT_ON__="${__NO__}"
__FILE_ON__="${__NO__}"
__NOSRC__="${__NO__}"
__NOINC__="${__NO__}"
__HELP_ON__="${__NO__}"
__MKFILE_FLAG__="${__OK__}"
__NAMESPACE__="${__NULL_STRING__}"
__TPL_FILE_ACTIVE__="${__TPL_FILE__}"

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Flags Area

__CREATE_C_FILE__="${__NO__}"

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Definition Function Area

# Description: Print the usage method and precautions from the help document
#   (.lib/help/mkfile.sh.txt).
# Args:
#   None
# Returns:
#   0 always
function _help_() {
	echo -e "$(cat "${__HELP_FILE__}")"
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
#   --namespace <ns>, --ns <ns>
#               - Append a namespace segment ('name' or 'name::name1::name2') to
#                 the namespace derived from --path or the template dirname
#   --cfile <name>, --cf <name>
#               - Create a C pair under test/rbb/c/{inc,src}; conflicts with
#                 --path, --root, and --file
# Returns:
#   0 on success, 1 on unknown parameter, conflicting flags, or missing
#   required parameter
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
			if [[ "${__OK__}" == "${__CREATE_C_FILE__}" ]]; then
				fmt_error "'--path' cannot be combined with '--cfile' or '--cf'"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			shift
			__PATH_ON__="${__OK__}"
			if (($# > 0)) && [[ "${1}" != -* ]]; then
				__SUBPATH__="${1}"
				shift
			fi
			;;
		--file)
			if [[ "${__OK__}" == "${__CREATE_C_FILE__}" ]]; then
				fmt_error "'--file' cannot be combined with '--cfile' or '--cf'"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			if (($# < 2)) || [[ "${2}" == -* ]]; then
				fmt_error "'--file ?' Provide a base name after the parameter"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			shift
			__FILE_NAME__="${1}"
			__FILE_ON__="${__OK__}"
			shift
			;;
		--root)
			if [[ "${__OK__}" == "${__CREATE_C_FILE__}" ]]; then
				fmt_error "'--root' cannot be combined with '--cfile' or '--cf'"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			if (($# < 2)) || [[ "${2}" == -* ]]; then
				fmt_error "'--root ?' Provide a root path after the parameter"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			shift
			__ROOT_ON__="${__OK__}"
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
			fmt_warn "Source file creation is disabled; the source file will be skipped"
			;;
		--noinc)
			shift
			__NOINC__="${__OK__}"
			fmt_warn "Header file creation is disabled; the header file will be skipped"
			;;
		--namespace | --ns)
			if (($# < 2)) || [[ "${2}" == -* ]]; then
				fmt_error "'--namespace ?' Provide a namespace after the parameter"
				fmt_error "Expected: name or name::name1::name2"
				fmt_error "The flag can be abbreviated as '--ns'"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			shift
			__NAMESPACE__="${1}"
			shift
			;;
		--cfile | --cf)
			if [[ "${__OK__}" == "${__PATH_ON__}" ]] ||
				[[ "${__OK__}" == "${__ROOT_ON__}" ]] ||
				[[ "${__OK__}" == "${__FILE_ON__}" ]]; then
				fmt_error "'--cfile' cannot be combined with '--path', '--root', or '--file'"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			if (($# < 2)) || [[ "${2}" == -* ]]; then
				fmt_error "'--cfile ?' Provide a 'c file' after the parameter"
				fmt_error "Expected: --cfile name or --cfile name1_name2"
				fmt_error "The flag can be abbreviated as '--cf'"
				__MKFILE_FLAG__="${__NO__}"
				return 1
			fi
			shift
			__FILE_NAME__="${1}"
			shift
			__CREATE_C_FILE__="${__OK__}"
			__ROOT__="${__ROOT_TEST_FOR_C__}"
			__PREFIX__="${__PREFIX_C__}"
			;;
		*)
			fmt_panic "Unknown parameter '${1}'"
			__MKFILE_FLAG__="${__NO__}"
			return 1
			;;
		esac
	done

	if [[ "${__NO__}" == "${__CREATE_C_FILE__}" ]] && [[ "${__NO__}" == "${__PATH_ON__}" ]]; then
		fmt_error "Missing required parameter '--path'"
		__MKFILE_FLAG__="${__NO__}"
		return 1
	fi
	if [[ -z "${__FILE_NAME__}" ]]; then
		if [[ "${__OK__}" == "${__CREATE_C_FILE__}" ]]; then
			fmt_error "Missing required parameter '--cfile' or '--cf'"
		else
			fmt_error "Missing required parameter '--file'"
		fi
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
	if [[ "${__OK__}" == "${__CREATE_C_FILE__}" ]]; then
		fmt_info "Language  : C"
		fmt_info "File name : ${__FILE_NAME__}"
		fmt_info "Create h  : ${create_hpp_}"
		fmt_info "Create c  : ${create_cpp_}"
	else
		fmt_info "Sub path  : ${__SUBPATH__}"
		fmt_info "File name : ${__FILE_NAME__}"
		fmt_info "Create hpp: ${create_hpp_}"
		fmt_info "Create cpp: ${create_cpp_}"
		if [[ "${__NAMESPACE__}" != "${__NULL_STRING__}" ]]; then
			fmt_info "Namespace : ${__NAMESPACE__}"
		fi
	fi
	return 0
}

# Description: Read the first KEY=VALUE entry from an ini file. The value is
#   normalized: an inline hash comment and surrounding blanks are removed,
#   and one layer of surrounding double quotes is stripped.
# Args:
#   $1 - Ini file path
#   $2 - Key name
# Returns:
#   0 on success with the value on stdout, 1 when the key is absent
function _ini_value_() {
	local ini_="${1}"
	local key_="${2}"
	local line_=""
	local value_=""
	local q_='"'

	while IFS= read -r line_ || [[ -n "${line_}" ]]; do
		case "${line_}" in
		"${key_}="*)
			value_="${line_#*=}"
			value_="${value_%%#*}"
			while [[ -n "${value_}" ]] && [[ "${value_}" == *[[:space:]] ]]; do
				value_="${value_%?}"
			done
			while [[ -n "${value_}" ]] && [[ "${value_}" == [[:space:]]* ]]; do
				value_="${value_#?}"
			done
			if [[ "${value_}" == "${q_}"* ]] && [[ "${value_}" == *"${q_}" ]] &&
				((${#value_} >= 2)); then
				value_="${value_:1:${#value_}-2}"
			fi
			echo -e "${value_}"
			return 0
			;;
		esac
	done <"${ini_}"
	return 1
}

# Description: Print the body of one template section from the active
#   template file (.cfg/cxx.ini or .cfg/c23.ini). Section headers are matched
#   exactly; ini comment lines (a hash followed by a space or end of line) are
#   omitted, preprocessor lines are kept.
# Args:
#   $1 - Section name without brackets
# Returns:
#   0 always with the body on stdout
function _tpl_section_() {
	local section_="${1}"
	local line_=""
	local in_section_="${__NO__}"

	while IFS= read -r line_ || [[ -n "${line_}" ]]; do
		case "${line_}" in
		"["*"]")
			if [[ "${line_}" == "[${section_}]" ]]; then
				in_section_="${__OK__}"
			else
				in_section_="${__NO__}"
			fi
			continue
			;;
		esac
		if [[ "${__NO__}" == "${in_section_}" ]]; then
			continue
		fi
		if [[ "${line_}" == "#" ]] || [[ "${line_}" == "# "* ]]; then
			continue
		fi
		echo -e "${line_}"
	done <"${__TPL_FILE_ACTIVE__}"
	return 0
}

# Description: Print the shared author banner from the [SHARED TEMPLATE]
#   section, with the creation date and values loaded from author.ini and
#   .project.ini.
# Args:
#   None
# Returns:
#   0 always with the banner on stdout
function _tpl_banner_() {
	local user_=""
	local mail_=""
	local license_=""
	local date_=""
	local line_=""
	local out_=""

	user_="$(_ini_value_ "${__AUTHOR_INI__}" "USER")"
	mail_="$(_ini_value_ "${__AUTHOR_INI__}" "MAIL")"
	license_="$(_ini_value_ "${__PROJECT_INI__}" "LICENSE")"
	date_="$(date +"%Y - %m - %d")"

	while IFS= read -r line_ || [[ -n "${line_}" ]]; do
		case "${line_}" in
		*"Date   :"*)
			out_="${out_} * Date   : ${date_}"$'\n'
			;;
		*"Author :"*)
			out_="${out_} * Author : ${user_}"$'\n'
			;;
		*"E-Mail :"*)
			out_="${out_} * E-Mail : ${mail_}"$'\n'
			;;
		*"License:"*)
			out_="${out_} * License: ${license_}"$'\n'
			;;
		*)
			out_="${out_}${line_}"$'\n'
			;;
		esac
	done <<<"$(_tpl_section_ "SHARED TEMPLATE")"
	echo -ne "${out_}"
}

# Description: Render a template body and write it to a target file.
#   The include([SHARED TEMPLATE]) directive is replaced by the author
#   banner; the filename placeholder is replaced by the base file name and
#   [DIRNAME] by the namespace segment (an empty segment collapses the
#   dangling namespace separator).
# Args:
#   $1 - Target file path
#   $2 - Template section name without brackets
#   $3 - Namespace segment (dirname), may be empty
# Returns:
#   0 on success, 1 when the template section is empty
function _init_file_() {
	local target_="${1}"
	local section_="${2}"
	local dirname_="${3}"
	local body_=""
	local banner_=""
	local line_=""
	local out_=""

	body_="$(_tpl_section_ "${section_}")"
	if [[ -z "${body_}" ]]; then
		fmt_panic "Empty template section: ${section_}"
		return 1
	fi
	banner_="$(_tpl_banner_)"

	while IFS= read -r line_ || [[ -n "${line_}" ]]; do
		if [[ "${line_}" == "include([SHARED TEMPLATE])" ]]; then
			out_="${out_}${banner_}"$'\n'
			continue
		fi
		line_="${line_//filename/${__FILE_NAME__}}"
		line_="${line_//FILENAME/${__FILE_NAME__^^}}"
		if [[ -n "${dirname_}" ]]; then
			line_="${line_//"[DIRNAME]"/${dirname_}}"
		else
			line_="${line_//"::[DIRNAME]"/}"
			line_="${line_//"[DIRNAME]"/}"
		fi
		out_="${out_}${line_}"$'\n'
	done <<<"${body_}"

	echo -ne "${out_}" >"${target_}"
	return 0
}

# Description: Validate the scaffolding request and create the enabled files
#   (header and/or source; --nosrc and --noinc each skip one side) with
#   content rendered from .cfg/cxx.ini or .cfg/c23.ini. Directories are never
#   created and existing files are never overwritten.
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
	local h_file_=""
	local c_file_=""
	local h_suf_=""
	local c_suf_=""
	local h_section_=""
	local c_section_=""
	local dirname_=""
	local ns_=""

	if [[ "${__OK__}" == "${__CREATE_C_FILE__}" ]]; then
		__TPL_FILE_ACTIVE__="${__TPL_FILE_FOR_C__}"
	else
		__TPL_FILE_ACTIVE__="${__TPL_FILE__}"
	fi

	if [[ -z "${__FILE_NAME__}" ]] || [[ "${__FILE_NAME__}" == *[!A-Za-z0-9_]* ]]; then
		fmt_panic "Invalid file name '${__FILE_NAME__}': expected [A-Za-z0-9_]+ without prefix or suffix"
		return 1
	fi
	if [[ "${__FILE_NAME__}" == "${__PREFIX_NORMAL__}_"* ]] ||
		[[ "${__FILE_NAME__}" == "${__PREFIX_TEST__}_"* ]] ||
		[[ "${__FILE_NAME__}" == "${__PREFIX_C__}_"* ]]; then
		fmt_panic "Invalid file name '${__FILE_NAME__}': must not carry a reserved project prefix"
		return 1
	fi

	if [[ ! -f "${__TPL_FILE_ACTIVE__}" ]]; then
		fmt_panic "Missing template file: ${__TPL_FILE_ACTIVE__}"
		return 1
	fi
	if [[ ! -f "${__AUTHOR_INI__}" ]]; then
		fmt_panic "Missing identity file: ${__AUTHOR_INI__}"
		return 1
	fi
	if [[ ! -f "${__PROJECT_INI__}" ]]; then
		fmt_panic "Missing metadata file: ${__PROJECT_INI__}"
		return 1
	fi

	if [[ -n "${__SUBPATH__}" ]]; then
		if [[ "${__SUBPATH__}" == "rbb" ]] || [[ "${__SUBPATH__}" == "inc" ]] || [[ "${__SUBPATH__}" == "src" ]]; then
			fmt_panic "Invalid subpath name '${__SUBPATH__}': the project prohibits using the source code root path as a subpath name"
			return 1
		fi
		if [[ "${__SUBPATH__}" == /* ]] || [[ "${__SUBPATH__}" == *..* ]] ||
			[[ "${__SUBPATH__}" == *//* ]] || [[ "${__SUBPATH__}" == */ ]] ||
			[[ "${__SUBPATH__}" == *[!A-Za-z0-9_/]* ]]; then
			fmt_panic "Invalid subpath '${__SUBPATH__}': expected relative segments of [A-Za-z0-9_]+"
			return 1
		fi
	fi

	if [[ "${__NAMESPACE__}" != "${__NULL_STRING__}" ]]; then
		ns_="${__NAMESPACE__}"
		if [[ ! "${ns_}" =~ ^[A-Za-z_][A-Za-z0-9_]*(::[A-Za-z_][A-Za-z0-9_]*)*$ ]]; then
			fmt_panic "Invalid namespace '${ns_}': expected 'name' or 'name::name1::name2'"
			return 1
		fi
	fi

	inc_dir_="${__PROJECT__}/${__ROOT__}/${__INC__}"
	src_dir_="${__PROJECT__}/${__ROOT__}/${__SRC__}"
	if [[ -n "${__SUBPATH__}" ]]; then
		inc_dir_="${__PROJECT__}/${__ROOT__}/${__SUBPATH__}/${__INC__}"
		src_dir_="${__PROJECT__}/${__ROOT__}/${__SUBPATH__}/${__SRC__}"
	fi

	if [[ "${__OK__}" == "${__CREATE_C_FILE__}" ]]; then
		h_suf_="${__SUF_H__}"
		c_suf_="${__SUF_C__}"
		h_section_="C23 HEADER FILE (TEST MODE)"
		c_section_="C SOURCE FILE (TEST MODE)"
		dirname_=""
	else
		h_suf_="${__SUF_HPP__}"
		c_suf_="${__SUF_CPP__}"
		if [[ "${__PREFIX_TEST__}" == "${__PREFIX__}" ]]; then
			h_section_="CPP HEADER FILE (TEST MODE)"
			c_section_="CPP SOURCE FILE (TEST MODE)"
		else
			h_section_="CPP HEADER FILE"
			c_section_="CPP SOURCE FILE"
		fi
		if [[ -n "${__SUBPATH__}" ]]; then
			dirname_="${__SUBPATH__//"/"/::}"
		else
			dirname_="$(_ini_value_ "${__TPL_FILE_ACTIVE__}" "dirname")"
		fi
		if [[ -n "${ns_}" ]]; then
			if [[ -n "${dirname_}" ]]; then
				dirname_="${dirname_}::${ns_}"
			else
				dirname_="${ns_}"
			fi
		fi
	fi

	if [[ "${__NO__}" == "${__NOINC__}" ]]; then
		h_file_="${inc_dir_}/${__PREFIX__}_${__FILE_NAME__}${h_suf_}"
	fi
	if [[ "${__NO__}" == "${__NOSRC__}" ]]; then
		c_file_="${src_dir_}/${__PREFIX__}_${__FILE_NAME__}${c_suf_}"
	fi

	if [[ "${__NO__}" == "${__NOINC__}" ]]; then
		if [[ ! -d "${inc_dir_}" ]]; then
			fmt_panic "Missing target directory: ${inc_dir_}"
			return 1
		fi
		if [[ -e "${h_file_}" ]]; then
			fmt_panic "Target already exists: ${h_file_}"
			return 1
		fi
	fi
	if [[ "${__NO__}" == "${__NOSRC__}" ]]; then
		if [[ ! -d "${src_dir_}" ]]; then
			fmt_panic "Missing target directory: ${src_dir_}"
			return 1
		fi
		if [[ -e "${c_file_}" ]]; then
			fmt_panic "Target already exists: ${c_file_}"
			return 1
		fi
	fi

	if [[ "${__NO__}" == "${__NOINC__}" ]]; then
		if ! _init_file_ "${h_file_}" "${h_section_}" "${dirname_}"; then
			return 1
		fi
		fmt_done "Created ${h_file_}"
	fi
	if [[ "${__NO__}" == "${__NOSRC__}" ]]; then
		if ! _init_file_ "${c_file_}" "${c_section_}" "${dirname_}"; then
			return 1
		fi
		fmt_done "Created ${c_file_}"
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

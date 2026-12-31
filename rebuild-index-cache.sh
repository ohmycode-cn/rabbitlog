#!/bin/bash

###############################################################################
# Bash Shell Code Style Guidelines For Project:doc/guidelines/bash.md
# Author  : ohmycode-cn
# Email   : ohcode@163.com
# Date    : 2027 - 01 - 01
# LICENSE : GPL3.0
# Bash std: bash 5.0 plus
# File Introduction:
# - Rebuild the clangd index cache for the rabbitlog project.
# - Remove project-level and user-level clangd caches, then stop running
#   clangd processes so the editor restarts with a clean index.
# - Supported flags: --help, --dis-ansi.
###############################################################################

###############################################################################
# __START:
# Initialization resource and shell environment guard

if [[ "${0}" != "${BASH_SOURCE[0]}" ]]; then
	echo -e "PANIC: Usage 'bash rebuild-index-cache.sh [--param]'"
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

__PROJECT__="$(pwd)"
readonly __PROJECT__

__LOCAL_CACHE__="${__PROJECT__}/.cache/clangd"
readonly __LOCAL_CACHE__

__GLOBAL_CACHE__="${HOME}/.cache/clangd"
readonly __GLOBAL_CACHE__

__COMPILE_DB__="${__PROJECT__}/build/compile_commands.json"
readonly __COMPILE_DB__

__HELP_FILE__="${__PROJECT__}/.lib/help/rebuild-index-cache.sh.txt"
readonly __HELP_FILE__

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition mutable Area

__HELP_ON__="${__NO__}"
__CACHE_FLAG__="${__OK__}"

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Definition Function Area

# Description: Print the usage method and precautions from the help document
#   (.lib/help/rebuild-index-cache.sh.txt).
# Args:
#   None
# Returns:
#   0 always
function _help_() {
	echo -e "$(cat "${__HELP_FILE__}")"
	return 0
}

# Description: Parse command-line flags and set the cache rebuild options.
#   Flags are consumed left to right.
# Args:
#   --help    - Print usage and precautions, then finish successfully
# Returns:
#   0 on success, 1 on unknown parameter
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
		*)
			fmt_panic "Unknown parameter '${1}'"
			__CACHE_FLAG__="${__NO__}"
			return 1
			;;
		esac
	done
	fmt_done "Parsing completed"
	return 0
}

# Description: Report whether the CMake compilation database used by clangd
#   is present.
# Args:
#   None
# Returns:
#   0 always
function _check_compile_db_() {
	if [[ -f "${__COMPILE_DB__}" ]]; then
		fmt_info "Compilation database: ${__COMPILE_DB__}"
	else
		fmt_warn "Missing compilation database: ${__COMPILE_DB__}"
		fmt_warn "Configure CMake (for example with 'bash runcmp.sh') before restarting clangd"
	fi
	return 0
}

# Description: Remove one clangd cache directory when it exists.
# Args:
#   $1 - Cache directory path
# Returns:
#   0 on success, 1 when removal fails
function _clean_cache_() {
	local dir_="${1}"
	if [[ ! -d "${dir_}" ]]; then
		fmt_info "Cache not present: ${dir_}"
		return 0
	fi
	if ! rm -rf "${dir_}"; then
		fmt_panic "Failed to remove cache: ${dir_}"
		return 1
	fi
	fmt_done "Removed ${dir_}"
	return 0
}

# Description: Stop running clangd processes so the editor restarts them with
#   a freshly built index cache.
# Args:
#   None
# Returns:
#   0 always
function _restart_clangd_() {
	if ! command -v clangd >/dev/null 2>&1; then
		fmt_warn "clangd not found in PATH; skipped process restart"
		return 0
	fi
	if ! pgrep -x clangd >/dev/null 2>&1; then
		fmt_info "No running clangd process found"
		return 0
	fi
	pkill -x clangd || true
	sleep 1
	if pgrep -x clangd >/dev/null 2>&1; then
		pkill -9 -x clangd || true
		sleep 1
	fi
	if pgrep -x clangd >/dev/null 2>&1; then
		fmt_warn "clangd is still running; restart the language server from the editor"
	else
		fmt_done "Stopped clangd; the editor will restart it with a clean cache"
	fi
	return 0
}

# Description: Run the cache rebuild workflow: validate the compilation
#   database, remove project and user clangd caches, and restart clangd.
# Args:
#   None
# Returns:
#   0 on success, 1 when cache removal fails
function _rebuild_() {
	fmt_info "Rebuilding clangd index cache"
	_check_compile_db_
	if ! _clean_cache_ "${__LOCAL_CACHE__}"; then
		return 1
	fi
	if ! _clean_cache_ "${__GLOBAL_CACHE__}"; then
		return 1
	fi
	_restart_clangd_
	fmt_done "clangd index cache rebuild completed"
	return 0
}

# Description: Script entry point; parse flags and rebuild the index cache.
# Args:
#   $@ - Command-line flags forwarded to _parser_
# Returns:
#   0 on success, 1 on parse or cache removal failure
function _main_() {
	fmt_info "Running main"
	_parser_ "${@}"
	if [[ "${__NO__}" == "${__CACHE_FLAG__}" ]]; then
		fmt_panic "Not meeting the conditions for cache rebuild, run 'bash rebuild-index-cache.sh --help' for usage"
		return 1
	fi
	if [[ "${__OK__}" == "${__HELP_ON__}" ]]; then
		return 0
	fi
	_rebuild_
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

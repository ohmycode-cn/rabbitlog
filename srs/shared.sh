#!/bin/bash

###############################################################################
# Bash Shell Code Style Guidelines For Project:doc/guidelines/bash.md
# Author  : ohmycode-cn
# Email   : ohcode@163.com
# Date    : 2026 - 12 - 01
# LICENSE : GPL3.0
# Bash std: bash 5.0 plus
# File Introduction:
# - This file is a shared resource script, so please don’t source it directly 
#   in the current environment. 
# - Users need to create a child bash from a parent bash to achieve resource 
#   isolation.
###############################################################################

###############################################################################
# __START:
# Constant Definition Immutable Area

# public: constant

ONECE_TIME="$(date +%F-%H-%M-%S-%3N)"
readonly ONECE_TIME

# private: constant

__NULL_STRING__=""
__NULL__="NULL"

readonly __NULL_STRING__
readonly __NULL__

__ANSI__="\033"
__FONT__="[0;"
__CHAR__="m"

readonly __ANSI__
readonly __FONT__
readonly __CHAR__

__NO__="no" # no -> false
__OK__="ok" # ok -> true

readonly __NO__
readonly __OK__

__COLON__=":"
readonly __COLON__

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition mutable Area

# __DIS_ANSI__ reads script argument $1; when it equals "${__OK__}" every
# ANSI color code collapses to the empty string so output stays plain-text.
__DIS_ANSI__="${1}"

if [[ "${__DIS_ANSI__}" == "${__OK__}" ]]; then
	__RESET__=$__NULL_STRING__
	__BLACK__=$__NULL_STRING__
	__RED__=$__NULL_STRING__
	__GREEN__=$__NULL_STRING__
	__YELLOW__=$__NULL_STRING__
	__BLUE__=$__NULL_STRING__
	__PURPLE__=$__NULL_STRING__
	__CYAN__=$__NULL_STRING__
	__WHITE__=$__NULL_STRING__
else
	__RESET__="${__ANSI__}${__FONT__}0${__CHAR__}"
	__BLACK__="${__ANSI__}${__FONT__}30${__CHAR__}"
	__RED__="${__ANSI__}${__FONT__}31${__CHAR__}"
	__GREEN__="${__ANSI__}${__FONT__}32${__CHAR__}"
	__YELLOW__="${__ANSI__}${__FONT__}33${__CHAR__}"
	__BLUE__="${__ANSI__}${__FONT__}34${__CHAR__}"
	__PURPLE__="${__ANSI__}${__FONT__}35${__CHAR__}"
	__CYAN__="${__ANSI__}${__FONT__}36${__CHAR__}"
	__WHITE__="${__ANSI__}${__FONT__}37${__CHAR__}"
fi

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Definition Function Area

# Description: Emit the current wall-clock timestamp in project log format.
# Args:
#   None
# Returns:
#   0 always
function now_time() {
	echo -e "${__YELLOW__}$(date +%F-%H-%M-%S-%3N)${__RESET__}"
}

# Description: Format and emit one log line with level prefix, timestamp,
#   indentation, and optional ANSI coloring. Flags are consumed left to right.
# Args:
#   --no-time     - Suppress the timestamp prefix
#   --space       - Emit an indented continuation line instead of a log line
#   --info        - Level prefix "INFO " (cyan)
#   --done        - Level prefix "DONE " (green)
#   --warn        - Level prefix "WARN " (yellow header / purple body)
#   --panic       - Level prefix "PANIC" (red)
#   --error       - Level prefix "ERROR" (red header / purple body)
#   --color       - Enable ANSI color codes for this line
#   --msgio <str> - Message body to print; consumes the following argument
# Returns:
#   0 on success, 1 on unknown parameter
function _fmtout_() {
	local flag_on_space_="${__NO__}"
	local flag_on_clr_="${__NO__}"

	local clr_hc_=""
	local clr_bc_=""
	local clr_rt_=""

	local prefix_=""
	local msgstr_=""

	local space_=""
	local stime_=""
	stime_="$(now_time) "

	while (( $# > 0 )); do
		case "${1}" in
			--no-time)
				shift
				stime_=""
				;;
			--space)
				shift
				flag_on_space_="${__OK__}"
				space_="       "
				;;
			--info)
				shift
				prefix_="INFO "
				clr_hc_="${__CYAN__}"
				clr_bc_="${__CYAN__}"
				;;
			--done)
				shift
				prefix_="DONE "
				clr_hc_="${__GREEN__}"
				clr_bc_="${__GREEN__}"
				;;
			--warn)
				shift
				prefix_="WARN "
				clr_hc_="${__YELLOW__}"
				clr_bc_="${__PURPLE__}"
				;;
			--panic)
				shift
				prefix_="PANIC"
				clr_hc_="${__RED__}"
				clr_bc_="${__RED__}"
				;;
			--error)
				shift
				prefix_="ERROR"
				clr_hc_="${__RED__}"
				clr_bc_="${__PURPLE__}"
				;;
			--color)
				shift
				flag_on_clr_="${__OK__}"
				;;
			--msgio)
				shift
				msgstr_="${1}"
				shift
				;;
			*)
				echo -e "Inner Panic: Unknown parameter '${1}'"
				return 1
				;;
		esac
	done

	if [[ "${__NO__}" == "${flag_on_clr_}" ]]; then
		clr_bc_=""
		clr_hc_=""
		clr_rt_=""
	else
		clr_rt_="${__RESET__}"
	fi

	if [[ "${__OK__}" == "${flag_on_space_}" ]]; then
		echo -e "${space_}${clr_bc_}${msgstr_}${clr_rt_}"
	else
		echo -e "${stime_}${clr_hc_}${prefix_}${clr_rt_}${clr_bc_}${msgstr_}${clr_rt_}"
	fi

	return 0
}

# Description: Emit a colored indented continuation line via _fmtout_.
# Args:
#   $1 - Message body to print
# Returns:
#   0 on success, 1 on error propagated from _fmtout_
function fmt_continue() {
	_fmtout_ --color --msgio "${1}" --space
}

# Description: Emit a colored INFO-level log line via _fmtout_.
# Args:
#   $1 - Message body to print
# Returns:
#   0 on success, 1 on error propagated from _fmtout_
function fmt_info() {
	_fmtout_ --color --msgio "${1}" --info
}

# Description: Emit a colored DONE-level log line via _fmtout_.
# Args:
#   $1 - Message body to print
# Returns:
#   0 on success, 1 on error propagated from _fmtout_
function fmt_done() {
	_fmtout_ --color --msgio "${1}" --done
}

# Description: Emit a colored WARN-level log line via _fmtout_.
# Args:
#   $1 - Message body to print
# Returns:
#   0 on success, 1 on error propagated from _fmtout_
function fmt_warn() {
	_fmtout_ --color --msgio "${1}" --warn
}

# Description: Emit a colored ERROR-level log line via _fmtout_.
# Args:
#   $1 - Message body to print
# Returns:
#   0 on success, 1 on error propagated from _fmtout_
function fmt_error() {
	_fmtout_ --color --msgio "${1}" --error
}

# Description: Emit a colored PANIC-level log line via _fmtout_.
# Args:
#   $1 - Message body to print
# Returns:
#   0 on success, 1 on error propagated from _fmtout_
function fmt_panic() {
	_fmtout_ --color --msgio "${1}" --panic
}

# __ENDOF;
###############################################################################


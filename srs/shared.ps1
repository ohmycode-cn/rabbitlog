###############################################################################
# PowerShell Code Style Guidelines For Project:doc/guidelines/powershell.md
# Author  : ohmycode-cn
# Email   : ohcode@163.com
# Date    : 2026 - 12 - 01
# LICENSE : GPL3.0
# PS std  : PowerShell 7.0 plus
# File Introduction:
# - This file is a shared resource script, so please don't dot-source it
#   directly in the current environment.
# - Users need to create a child PowerShell from a parent PowerShell to
#   achieve resource isolation.
###############################################################################

param(
	[Parameter(Mandatory = $false)]
	[string]$DisAnsi
)

###############################################################################
# __START:
# Constant Definition Immutable Area

# public: constant

Set-Variable -Name ONECE_TIME -Value (Get-Date -Format "yyyy-MM-dd-HH-mm-ss-fff") -Option ReadOnly

# private: constant

Set-Variable -Name __NULL_STRING__ -Value "" -Option ReadOnly
Set-Variable -Name __NULL__ -Value "NULL" -Option ReadOnly

Set-Variable -Name __ANSI__ -Value "`e" -Option ReadOnly
Set-Variable -Name __FONT__ -Value "[0;" -Option ReadOnly
Set-Variable -Name __CHAR__ -Value "m" -Option ReadOnly

Set-Variable -Name __NO__ -Value "no" -Option ReadOnly
Set-Variable -Name __OK__ -Value "ok" -Option ReadOnly

Set-Variable -Name __COLON__ -Value ":" -Option ReadOnly

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition mutable Area

# __DIS_ANSI__ reads script parameter $DisAnsi; when it equals $__OK__ every
# ANSI color code collapses to the empty string so output stays plain-text.
$__DIS_ANSI__ = $DisAnsi

if ($__DIS_ANSI__ -eq $__OK__) {
	$__RESET__ = $__NULL_STRING__
	$__BLACK__ = $__NULL_STRING__
	$__RED__ = $__NULL_STRING__
	$__GREEN__ = $__NULL_STRING__
	$__YELLOW__ = $__NULL_STRING__
	$__BLUE__ = $__NULL_STRING__
	$__PURPLE__ = $__NULL_STRING__
	$__CYAN__ = $__NULL_STRING__
	$__WHITE__ = $__NULL_STRING__
} else {
	$__RESET__ = "${__ANSI__}${__FONT__}0${__CHAR__}"
	$__BLACK__ = "${__ANSI__}${__FONT__}30${__CHAR__}"
	$__RED__ = "${__ANSI__}${__FONT__}31${__CHAR__}"
	$__GREEN__ = "${__ANSI__}${__FONT__}32${__CHAR__}"
	$__YELLOW__ = "${__ANSI__}${__FONT__}33${__CHAR__}"
	$__BLUE__ = "${__ANSI__}${__FONT__}34${__CHAR__}"
	$__PURPLE__ = "${__ANSI__}${__FONT__}35${__CHAR__}"
	$__CYAN__ = "${__ANSI__}${__FONT__}36${__CHAR__}"
	$__WHITE__ = "${__ANSI__}${__FONT__}37${__CHAR__}"
}

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Definition Function Area

# Description: Emit the current wall-clock timestamp in project log format.
# Args:
#   None
# Returns:
#   Timestamp string wrapped in yellow color codes
function now_time {
	Write-Output "${__YELLOW__}$(Get-Date -Format 'yyyy-MM-dd-HH-mm-ss-fff')${__RESET__}"
}

# Description: Format and emit one log line with level prefix, timestamp,
#   indentation, and optional ANSI coloring. Flags are consumed as named
#   parameters.
# Args:
#   -NoTime     - Suppress the timestamp prefix
#   -Space      - Emit an indented continuation line instead of a log line
#   -Info       - Level prefix "INFO " (cyan)
#   -Done       - Level prefix "DONE " (green)
#   -Warn       - Level prefix "WARN " (yellow header / purple body)
#   -Panic      - Level prefix "PANIC" (red)
#   -ErrorFlag  - Level prefix "ERROR" (red header / purple body)
#   -Color      - Enable ANSI color codes for this line
#   -Msgio      - Message body to print
# Returns:
#   Formatted log line on success
function _fmtout_ {
	param(
		[switch]$NoTime,
		[switch]$Space,
		[switch]$Info,
		[switch]$Done,
		[switch]$Warn,
		[switch]$Panic,
		[switch]$ErrorFlag,
		[switch]$Color,
		[string]$Msgio
	)

	$flag_on_space_ = $__NO__
	$flag_on_clr_ = $__NO__

	$clr_hc_ = $__NULL_STRING__
	$clr_bc_ = $__NULL_STRING__
	$clr_rt_ = $__NULL_STRING__

	$prefix_ = $__NULL_STRING__
	$msgstr_ = $Msgio

	$space_ = $__NULL_STRING__
	$stime_ = "$(now_time) "

	if ($NoTime) {
		$stime_ = $__NULL_STRING__
	}

	if ($Space) {
		$flag_on_space_ = $__OK__
		$space_ = "       "
	}

	if ($Info) {
		$prefix_ = "INFO : "
		$clr_hc_ = $__CYAN__
		$clr_bc_ = $__CYAN__
	}

	if ($Done) {
		$prefix_ = "DONE : "
		$clr_hc_ = $__GREEN__
		$clr_bc_ = $__GREEN__
	}

	if ($Warn) {
		$prefix_ = "WARN : "
		$clr_hc_ = $__YELLOW__
		$clr_bc_ = $__PURPLE__
	}

	if ($Panic) {
		$prefix_ = "PANIC: "
		$clr_hc_ = $__RED__
		$clr_bc_ = $__RED__
	}

	if ($ErrorFlag) {
		$prefix_ = "ERROR: "
		$clr_hc_ = $__RED__
		$clr_bc_ = $__PURPLE__
	}

	if ($Color) {
		$flag_on_clr_ = $__OK__
	}

	if ($flag_on_clr_ -eq $__NO__) {
		$clr_bc_ = $__NULL_STRING__
		$clr_hc_ = $__NULL_STRING__
		$clr_rt_ = $__NULL_STRING__
	} else {
		$clr_rt_ = $__RESET__
	}

	if ($flag_on_space_ -eq $__OK__) {
		Write-Output "${space_}${clr_bc_}${msgstr_}${clr_rt_}"
	} else {
		Write-Output "${stime_}${clr_hc_}${prefix_}${clr_rt_}${clr_bc_}${msgstr_}${clr_rt_}"
	}
}

# Description: Emit a colored indented continuation line via _fmtout_.
# Args:
#   $Msg - Message body to print
# Returns:
#   Formatted continuation line
function fmt_continue {
	param([string]$Msg)
	_fmtout_ -Color -Msgio $Msg -Space
}

# Description: Emit a colored INFO-level log line via _fmtout_.
# Args:
#   $Msg - Message body to print
# Returns:
#   Formatted log line
function fmt_info {
	param([string]$Msg)
	_fmtout_ -Color -Msgio $Msg -Info
}

# Description: Emit a colored DONE-level log line via _fmtout_.
# Args:
#   $Msg - Message body to print
# Returns:
#   Formatted log line
function fmt_done {
	param([string]$Msg)
	_fmtout_ -Color -Msgio $Msg -Done
}

# Description: Emit a colored WARN-level log line via _fmtout_.
# Args:
#   $Msg - Message body to print
# Returns:
#   Formatted log line
function fmt_warn {
	param([string]$Msg)
	_fmtout_ -Color -Msgio $Msg -Warn
}

# Description: Emit a colored ERROR-level log line via _fmtout_.
# Args:
#   $Msg - Message body to print
# Returns:
#   Formatted log line
function fmt_error {
	param([string]$Msg)
	_fmtout_ -Color -Msgio $Msg -ErrorFlag
}

# Description: Emit a colored PANIC-level log line via _fmtout_.
# Args:
#   $Msg - Message body to print
# Returns:
#   Formatted log line
function fmt_panic {
	param([string]$Msg)
	_fmtout_ -Color -Msgio $Msg -Panic
}

# __ENDOF;
###############################################################################

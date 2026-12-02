#!/bin/bash

###############################################################################
# Bash Shell Code Style Guidelines For Project:doc/guidelines/bash.md
# Author  : ohmycode-cn
# Email   : ohcode@163.com
# Date    : 2026 - 12 - 01
# LICENSE : GPL3.0
# Bash std: bash 5.0 plus
# File Introduction:
# - Unit test for srs/shared.sh
# - Sources shared.sh in a child bash to maintain resource isolation.
# - Scratch artifacts are written to project-local tmp/ for cross-platform
#   portability instead of a platform-specific temporary directory.
###############################################################################

# Resolve srs/shared.sh relative to this test file so the suite is
# runnable from any working directory.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SHARED_SH="${SCRIPT_DIR}/../../../srs/shared.sh"

# Project-local scratch directory for test artifacts; kept inside the
# repository so the suite stays cross-platform (no dependency on /tmp).
TMP_DIR="${SCRIPT_DIR}/../../../tmp"
mkdir -p "${TMP_DIR}"

# Global counters consumed by the final summary report.
TESTS_PASSED=0
TESTS_FAILED=0

# Description: Assert that an actual value equals the expected value.
# Args:
#   $1 - Test case description
#   $2 - Expected value
#   $3 - Actual value
# Returns:
#   0 always; records the outcome in TESTS_PASSED or TESTS_FAILED
function assert_eq() {
	local desc_="${1}"
	local expected_="${2}"
	local actual_="${3}"

	if [[ "${expected_}" == "${actual_}" ]]; then
		((TESTS_PASSED++))
		echo "  PASS: ${desc_}"
	else
		((TESTS_FAILED++))
		echo "  FAIL: ${desc_}"
		echo "    expected: '${expected_}'"
		echo "    actual:   '${actual_}'"
	fi
}

# Description: Assert that an actual value matches an extended regular
#   expression and record the test outcome.
# Args:
#   $1 - Test case description
#   $2 - Extended regular expression pattern (deliberately unquoted so the
#        =~ operator applies regex semantics)
#   $3 - Actual value
# Returns:
#   0 always; records the outcome in TESTS_PASSED or TESTS_FAILED
function assert_match() {
	local desc_="${1}"
	local pattern_="${2}"
	local actual_="${3}"

	if [[ "${actual_}" =~ ${pattern_} ]]; then
		((TESTS_PASSED++))
		echo "  PASS: ${desc_}"
	else
		((TESTS_FAILED++))
		echo "  FAIL: ${desc_}"
		echo "    pattern: '${pattern_}'"
		echo "    actual:  '${actual_}'"
	fi
}

# Description: Assert that a return code equals the expected value and
#   record the test outcome.
# Args:
#   $1 - Test case description
#   $2 - Expected return code
#   $3 - Actual return code
# Returns:
#   0 always; records the outcome in TESTS_PASSED or TESTS_FAILED
function assert_rc() {
	local desc_="${1}"
	local expected_rc_="${2}"
	local actual_rc_="${3}"

	if [[ "${expected_rc_}" -eq "${actual_rc_}" ]]; then
		((TESTS_PASSED++))
		echo "  PASS: ${desc_}"
	else
		((TESTS_FAILED++))
		echo "  FAIL: ${desc_}"
		echo "    expected rc: ${expected_rc_}"
		echo "    actual rc:   ${actual_rc_}"
	fi
}

###############################################################################
# Test Group 1: Immutable Constants
###############################################################################
echo "=== Test Group 1: Immutable Constants ==="

bash -c '
	source "'"${SHARED_SH}"'"
	for v in ONECE_TIME __NULL_STRING__ __NULL__ __ANSI__ __FONT__ __CHAR__ __NO__ __OK__ __COLON__; do
		if declare -p "${v}" 2>/dev/null | grep -q -- "-r"; then
			echo "RO:${v}"
		else
			echo "RW:${v}"
		fi
	done
	echo "VAL:${__NULL_STRING__}"
	echo "VAL:${__NULL__}"
	echo "VAL:${__ANSI__}"
	echo "VAL:${__FONT__}"
	echo "VAL:${__CHAR__}"
	echo "VAL:${__NO__}"
	echo "VAL:${__OK__}"
	echo "VAL:${__COLON__}"
' > "${TMP_DIR}/immutable_out.txt"

while IFS= read -r line_; do
	case "${line_}" in
		RO:*) assert_eq "readonly ${line_#RO:}" "RO:${line_#RO:}" "${line_}" ;;
		RW:*) assert_eq "readonly ${line_#RW:}" "RO:${line_#RW:}" "${line_}" ;;
	esac
done < "${TMP_DIR}/immutable_out.txt"

mapfile -t val_lines_ < <(grep '^VAL:' "${TMP_DIR}/immutable_out.txt")
assert_eq "__NULL_STRING__ value" "VAL:" "${val_lines_[0]}"
assert_eq "__NULL__ value" "VAL:NULL" "${val_lines_[1]}"
assert_eq "__ANSI__ value" "VAL:\033" "${val_lines_[2]}"
assert_eq "__FONT__ value" "VAL:[0;" "${val_lines_[3]}"
assert_eq "__CHAR__ value" "VAL:m" "${val_lines_[4]}"
assert_eq "__NO__ value" "VAL:no" "${val_lines_[5]}"
assert_eq "__OK__ value" "VAL:ok" "${val_lines_[6]}"
assert_eq "__COLON__ value" "VAL::" "${val_lines_[7]}"

###############################################################################
# Test Group 2: Mutable Constants — ANSI Disabled (__DIS_ANSI__=ok)
###############################################################################
echo ""
echo "=== Test Group 2: Mutable Constants (ANSI disabled) ==="

bash -c '
	source "'"${SHARED_SH}"'" ok
	echo "RESET:${__RESET__}"
	echo "BLACK:${__BLACK__}"
	echo "RED:${__RED__}"
	echo "GREEN:${__GREEN__}"
	echo "YELLOW:${__YELLOW__}"
	echo "BLUE:${__BLUE__}"
	echo "PURPLE:${__PURPLE__}"
	echo "CYAN:${__CYAN__}"
	echo "WHITE:${__WHITE__}"
' > "${TMP_DIR}/dis_ansi_out.txt"

mapfile -t dis_lines_ < "${TMP_DIR}/dis_ansi_out.txt"
assert_eq "__RESET__ disabled" "RESET:" "${dis_lines_[0]}"
assert_eq "__BLACK__ disabled" "BLACK:" "${dis_lines_[1]}"
assert_eq "__RED__ disabled" "RED:" "${dis_lines_[2]}"
assert_eq "__GREEN__ disabled" "GREEN:" "${dis_lines_[3]}"
assert_eq "__YELLOW__ disabled" "YELLOW:" "${dis_lines_[4]}"
assert_eq "__BLUE__ disabled" "BLUE:" "${dis_lines_[5]}"
assert_eq "__PURPLE__ disabled" "PURPLE:" "${dis_lines_[6]}"
assert_eq "__CYAN__ disabled" "CYAN:" "${dis_lines_[7]}"
assert_eq "__WHITE__ disabled" "WHITE:" "${dis_lines_[8]}"

###############################################################################
# Test Group 3: Mutable Constants — ANSI Enabled (no argument)
###############################################################################
echo ""
echo "=== Test Group 3: Mutable Constants (ANSI enabled) ==="

bash -c '
	source "'"${SHARED_SH}"'"
	echo "RESET:${__RESET__}"
	echo "BLACK:${__BLACK__}"
	echo "RED:${__RED__}"
	echo "GREEN:${__GREEN__}"
	echo "YELLOW:${__YELLOW__}"
	echo "BLUE:${__BLUE__}"
	echo "PURPLE:${__PURPLE__}"
	echo "CYAN:${__CYAN__}"
	echo "WHITE:${__WHITE__}"
' > "${TMP_DIR}/ansi_out.txt"

mapfile -t ansi_lines_ < "${TMP_DIR}/ansi_out.txt"
assert_eq "__RESET__ enabled" "RESET:\033[0;0m" "${ansi_lines_[0]}"
assert_eq "__BLACK__ enabled" "BLACK:\033[0;30m" "${ansi_lines_[1]}"
assert_eq "__RED__ enabled" "RED:\033[0;31m" "${ansi_lines_[2]}"
assert_eq "__GREEN__ enabled" "GREEN:\033[0;32m" "${ansi_lines_[3]}"
assert_eq "__YELLOW__ enabled" "YELLOW:\033[0;33m" "${ansi_lines_[4]}"
assert_eq "__BLUE__ enabled" "BLUE:\033[0;34m" "${ansi_lines_[5]}"
assert_eq "__PURPLE__ enabled" "PURPLE:\033[0;35m" "${ansi_lines_[6]}"
assert_eq "__CYAN__ enabled" "CYAN:\033[0;36m" "${ansi_lines_[7]}"
assert_eq "__WHITE__ enabled" "WHITE:\033[0;37m" "${ansi_lines_[8]}"

###############################################################################
# Test Group 4: now_time()
###############################################################################
echo ""
echo "=== Test Group 4: now_time() ==="

bash -c '
	source "'"${SHARED_SH}"'" ok
	now_time
' > "${TMP_DIR}/nowtime_out.txt"

nowtime_val_="$(cat "${TMP_DIR}/nowtime_out.txt")"
assert_match "now_time format" '[0-9]{4}-[0-9]{2}-[0-9]{2}-[0-9]{2}-[0-9]{2}-[0-9]{2}-[0-9]{3}' "${nowtime_val_}"

###############################################################################
# Test Group 5: _fmtout_() — basic flags
###############################################################################
echo ""
echo "=== Test Group 5: _fmtout_() basic flags ==="

result_="$(bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --info --msgio "hello"')"
assert_match "_fmtout_ --info prefix" 'INFO ' "${result_}"
assert_match "_fmtout_ --info message" 'hello' "${result_}"

result_="$(bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --done --msgio "finished"')"
assert_match "_fmtout_ --done prefix" 'DONE ' "${result_}"
assert_match "_fmtout_ --done message" 'finished' "${result_}"

result_="$(bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --warn --msgio "caution"')"
assert_match "_fmtout_ --warn prefix" 'WARN ' "${result_}"
assert_match "_fmtout_ --warn message" 'caution' "${result_}"

result_="$(bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --panic --msgio "critical"')"
assert_match "_fmtout_ --panic prefix" 'PANIC' "${result_}"
assert_match "_fmtout_ --panic message" 'critical' "${result_}"

result_="$(bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --error --msgio "bad thing"')"
assert_match "_fmtout_ --error prefix" 'ERROR' "${result_}"
assert_match "_fmtout_ --error message" 'bad thing' "${result_}"

###############################################################################
# Test Group 6: _fmtout_() — --no-time
###############################################################################
echo ""
echo "=== Test Group 6: _fmtout_() --no-time ==="

result_="$(bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --no-time --info --msgio "no timestamp"')"
assert_match "_fmtout_ --no-time no timestamp" '^INFO ' "${result_}"

result_="$(bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --info --msgio "with timestamp"')"
assert_match "_fmtout_ default has timestamp" '^[0-9]{4}-[0-9]{2}-[0-9]{2}' "${result_}"

###############################################################################
# Test Group 7: _fmtout_() — --space
###############################################################################
echo ""
echo "=== Test Group 7: _fmtout_() --space ==="

result_="$(bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --no-time --space --info --msgio "indented"')"
assert_match "_fmtout_ --space indented output" '^       indented$' "${result_}"

###############################################################################
# Test Group 8: _fmtout_() — --color
###############################################################################
echo ""
echo "=== Test Group 8: _fmtout_() --color ==="

result_="$(bash -c "source '${SHARED_SH}'; _fmtout_ --no-time --color --info --msgio 'colored'" 2>&1)"
assert_match "_fmtout_ --color includes ANSI" '\[0;' "${result_}"

result_="$(bash -c "source '${SHARED_SH}' ok; _fmtout_ --no-time --info --msgio 'plain'" 2>&1)"
if [[ "${result_}" == *$'\033'* ]]; then
	assert_eq "_fmtout_ without --color has no ANSI" "no-ansi" "has-ansi"
else
	assert_eq "_fmtout_ without --color has no ANSI" "no-ansi" "no-ansi"
fi

###############################################################################
# Test Group 9: _fmtout_() — error handling
###############################################################################
echo ""
echo "=== Test Group 9: _fmtout_() error handling ==="

bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --bogus --msgio "x"' > /dev/null 2>&1
assert_rc "_fmtout_ unknown param returns 1" 1 $?

bash -c 'source "'"${SHARED_SH}"'" ok; _fmtout_ --info --msgio "ok"' > /dev/null 2>&1
assert_rc "_fmtout_ valid call returns 0" 0 $?

###############################################################################
# Summary
###############################################################################
echo ""
echo "========================================="
echo "  Tests Passed: ${TESTS_PASSED}"
echo "  Tests Failed: ${TESTS_FAILED}"
echo "========================================="

if (( TESTS_FAILED > 0 )); then
	exit 1
fi
exit 0

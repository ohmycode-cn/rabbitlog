###############################################################################
# PowerShell Code Style Guidelines For Project:doc/guidelines/powershell.md
# Author  : ohmycode-cn
# Email   : ohcode@163.com
# Date    : 2026 - 12 - 01
# LICENSE : GPL3.0
# PS std  : PowerShell 7.0 plus
# File Introduction:
# - A script used for compiling and testing.
# - Two modes are supported: Mcmp (compile mode) and Mtest (test mode).
# - Supported flags: --Mcmp, --Mtest, --static, --ioflog, --init, --rebuild,
#   --std, --windows, --win, --help, --dis-ansi.
# - This script is restricted to Windows operating systems only.
###############################################################################

###############################################################################
# __START:
# Windows platform guard

if ($IsWindows -eq $false) {
	Write-Host "PANIC: runcmp.ps1 is only supported on Windows."
	exit 1
}

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Initialization resource and shell environment guard

$__SHARED__ = Join-Path (Get-Location).Path "srs/shared.ps1"

$RemainingArgs = $args
if ($args.Count -gt 0 -and $args[0] -eq "--dis-ansi") {
	. $__SHARED__ -DisAnsi "ok"
	Write-Host "INFO : ANSI disabled"
	$RemainingArgs = @($args | Select-Object -Skip 1)
	Write-Host "INFO : parameter one cleared"
} else {
	. $__SHARED__ -DisAnsi "no"
}

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition Immutable Area

Set-Variable -Name __UNIT_TEST_MODE__ -Value "unit_test" -Option ReadOnly
Set-Variable -Name __NORMAL_MODE__ -Value "normal" -Option ReadOnly

Set-Variable -Name __FALSE__ -Value "0" -Option ReadOnly
Set-Variable -Name __TRUE__ -Value "1" -Option ReadOnly

# Project include and src root

Set-Variable -Name __INC__ -Value "rbb/inc" -Option ReadOnly
Set-Variable -Name __SRC__ -Value "rbb/src" -Option ReadOnly

# Project test include and root

Set-Variable -Name __TEST_INC__ -Value "test/${__INC__}" -Option ReadOnly
Set-Variable -Name __TEST_SRC__ -Value "test/${__SRC__}" -Option ReadOnly

# Project test api framework and interface api/ ife/

Set-Variable -Name __TEST_API__ -Value "test/rbb/api" -Option ReadOnly
Set-Variable -Name __TEST_IFE__ -Value "test/rbb/ife" -Option ReadOnly

Set-Variable -Name __PROJECT__ -Value (Get-Location).Path -Option ReadOnly

Set-Variable -Name __HELP_FILE__ -Value (Join-Path $__PROJECT__ ".lib/help/runcmp.ps1.txt") -Option ReadOnly

Set-Variable -Name __CFG__ -Value (Join-Path $__PROJECT__ ".cfg") -Option ReadOnly

Set-Variable -Name __BIN__ -Value (Join-Path $__PROJECT__ "bin/rabbitlog") -Option ReadOnly

Set-Variable -Name __BUILD__ -Value (Join-Path $__PROJECT__ "build") -Option ReadOnly

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Constant Definition mutable Area

$__COMPILE_MODE__ = $__UNIT_TEST_MODE__
$__STATIC__ = $__FALSE__
$__IOFLOG__ = $__FALSE__
$__REBUILD__ = $__FALSE__
$__CLEAN__ = $__FALSE__
$__HELP_ON__ = $__FALSE__
$__COMPILE_FLAG__ = $__TRUE__
$__WINDOWS__ = $__FALSE__

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Definition Function Area

# Description: Print the usage method and precautions from the help document
#   (.lib/help/runcmp.ps1.txt).
# Args:
#   None
# Returns:
#   None always
function _help_ {
	Get-Content $__HELP_FILE__ -Raw | Write-Host
	return
}

# Description: Validate every file and directory entry listed in .cfg/env.ini.
#   Missing targets abort compilation.
# Args:
#   None
# Returns:
#   0 when all entries exist; throws on a missing target
function _init_env_ {
	fmt_info "Initializing development environment ......"
	$ini = Join-Path $__CFG__ "env.ini"
	$section = ""
	foreach ($line in Get-Content $ini) {
		$line = $line.Trim()
		if ([string]::IsNullOrEmpty($line)) { continue }
		if ($line.StartsWith("#")) { continue }
		if ($line -match '^\[(.+)\]$') {
			$section = $Matches[1]
			continue
		}
		$path = Join-Path $__PROJECT__ $line
		if (-not (Test-Path $path)) {
			fmt_panic "Missing target: [$section] $line"
			$script:__COMPILE_FLAG__ = $__FALSE__
			throw "Missing target: [$section] $line"
		}
		if (Test-Path $path -PathType Leaf) {
			fmt_info "[$section.....] $line"
		} else {
			fmt_info "[$section] $line"
		}
	}
}

# Description: Run an initialization command.
# Args:
#   $Cmd - Initialization command name (currently only "envr")
# Returns:
#   0 on success; throws on unknown command or failure
function _init_ {
	param([string]$Cmd)
	fmt_info "Running initialization"
	switch ($Cmd) {
		"envr" {
			_init_env_
		}
		default {
			fmt_panic "Unknown optional parameter command '$Cmd'"
			$script:__COMPILE_FLAG__ = $__FALSE__
			throw "Unknown optional parameter command '$Cmd'"
		}
	}
}

# Description: Parse command-line flags and set the mutable compile
#   configuration. Flags are consumed left to right.
# Args:
#   $CliArgs - Array of command-line flags
#   --help      - Print usage and precautions, then finish successfully
#   --Mcmp      - Select normal compile mode
#   --Mtest     - Select unit-test compile mode (default)
#   --static    - Enable static linking
#   --ioflog    - Enable log tracking
#   --init <cmd>  - Run an initialization command (envr)
#   --rebuild   - Skip configure and run the build stage only
#   --std <cmd> - Build maintenance: clean (--clean-first), rmall (wipe build/)
#   --windows, --win
#               - Export CMAKE_GENERATOR=Ninja; requires ninja in PATH
# Returns:
#   None on success
function _parser_ {
	param([string[]]$CliArgs)
	fmt_info "Parsing in progress"
	$cmp_mode_ = "unit test mode"
	$i = 0
	while ($i -lt $CliArgs.Count) {
		$arg = $CliArgs[$i]
		switch ($arg) {
			"--help" {
				_help_
				$script:__HELP_ON__ = $__TRUE__
				return
			}
			"--Mcmp" {
				$cmp_mode_ = "normal mode"
				$script:__COMPILE_MODE__ = $__NORMAL_MODE__
				$i++
			}
			"--Mtest" {
				$i++
			}
			"--static" {
				$script:__STATIC__ = $__TRUE__
				$i++
			}
			"--ioflog" {
				$script:__IOFLOG__ = $__TRUE__
				$i++
			}
			"--init" {
				if (($i + 1) -lt $CliArgs.Count -and $CliArgs[$i + 1] -notlike "-*") {
					$i++
					while ($i -lt $CliArgs.Count) {
						_init_ $CliArgs[$i]
						$i++
					}
				} else {
					fmt_error "'--init ?' Provide at least one optional parameter after the parameter"
					$script:__COMPILE_FLAG__ = $__FALSE__
					throw "'--init ?' Provide at least one optional parameter after the parameter"
				}
			}
			"--rebuild" {
				$script:__REBUILD__ = $__TRUE__
				$i++
			}
			"--std" {
				if (($i + 1) -ge $CliArgs.Count -or $CliArgs[$i + 1] -like "-*") {
					fmt_error "'--std ?' Provide at least one optional parameter after the parameter"
					$script:__COMPILE_FLAG__ = $__FALSE__
					throw "'--std ?' Provide at least one optional parameter after the parameter"
				}
				$i++
				while ($i -lt $CliArgs.Count -and $CliArgs[$i] -notlike "-*") {
					switch ($CliArgs[$i]) {
						"clean" {
							$script:__CLEAN__ = $__TRUE__
						}
						"rmall" {
							if (Test-Path $__BUILD__) {
								Remove-Item -Recurse -Force $__BUILD__
							}
							$script:__CLEAN__ = $__FALSE__
						}
						default {
							fmt_panic "Unknown optional parameter command '$($CliArgs[$i])'"
							$script:__COMPILE_FLAG__ = $__FALSE__
							throw "Unknown optional parameter command '$($CliArgs[$i])'"
						}
					}
					$i++
				}
			}
			{ $_ -eq "--windows" -or $_ -eq "--win" } {
				fmt_info "Enable windows env export"
				$script:__WINDOWS__ = $__TRUE__
				$i++
			}
			default {
				fmt_panic "Unknown parameter '$arg'"
				$script:__COMPILE_FLAG__ = $__FALSE__
				throw "Unknown parameter '$arg'"
			}
		}
	}
	fmt_done "Parsing completed"
	fmt_info "Flag value 1 represents true, 0 represents false"
	fmt_info "Compile mode: $cmp_mode_"
	fmt_info "Static  link: $__STATIC__"
	fmt_info "Log    track: $__IOFLOG__"
}

# Description: Export the CMake generator environment when Windows mode is
#   enabled.
# Args:
#   None
# Returns:
#   0 when Windows mode is disabled or the environment is prepared; throws
#   when ninja is unavailable in PATH
function _winset_ {
	if ($__WINDOWS__ -ne $__TRUE__) {
		return
	}
	if (-not (Get-Command ninja -ErrorAction SilentlyContinue)) {
		fmt_panic "Ninja not found in PATH"
		throw "Ninja not found in PATH"
	}
	$env:CMAKE_GENERATOR = "Ninja"
}

# Description: Configure and build the project into the build/ directory,
#   then execute the produced binary. All artifacts stay under build/.
# Args:
#   None
# Returns:
#   0 on success; throws on gate, configure, or build failure
function _cmpbin_ {
	fmt_info "Compiling"

	$macro_unit_test = "-DUNIT_TEST_MODE=OFF"

	if ($__COMPILE_MODE__ -eq $__UNIT_TEST_MODE__) {
		$macro_unit_test = "-DUNIT_TEST_MODE=ON"
	}

	if ($__COMPILE_FLAG__ -eq $__FALSE__) {
		fmt_error "Not meeting the conditions for compilation"
		throw "Not meeting the conditions for compilation"
	}

	if ($__REBUILD__ -eq $__FALSE__) {
		cmake -S $__PROJECT__ -B $__BUILD__ $macro_unit_test
		if ($LASTEXITCODE -ne 0) {
			fmt_panic "Failed to configure build tree"
			throw "Failed to configure build tree"
		}
	}

	if ($__CLEAN__ -eq $__TRUE__) {
		cmake --build $__BUILD__ --clean-first
	} else {
		cmake --build $__BUILD__
	}

	if ($LASTEXITCODE -ne 0) {
		fmt_panic "Failed to build binary program"
		throw "Failed to build binary program"
	}

	fmt_done "Successfully built binary program"
	& $__BIN__
	fmt_info "Execution exit code $LASTEXITCODE"
}

# Description: Script entry point; parse flags and run the compile stage.
# Args:
#   $CliArgs - Command-line flags forwarded to _parser_
# Returns:
#   None on success or when help is shown
function _main_ {
	param([string[]]$CliArgs)
	fmt_info "Running main"
	try {
		_parser_ $CliArgs
	} catch {
		$script:__COMPILE_FLAG__ = $__FALSE__
	}
	if ($__COMPILE_FLAG__ -eq $__FALSE__) {
		fmt_panic "Not meeting the conditions for compilation, run 'pwsh runcmp.ps1 --help' for usage"
		return
	}
	if ($__HELP_ON__ -eq $__TRUE__) {
		return
	}
	try {
		_winset_
		_cmpbin_
	} catch {
		# Error already reported by fmt_panic
	}
}

# __ENDOF;
###############################################################################

###############################################################################
# __START:
# Execute and constant return zero

try {
	_main_ $RemainingArgs
} catch {
	# Error already reported by fmt_panic
}

exit 0 # constant return 0.

# __ENDOF;
###############################################################################

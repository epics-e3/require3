# CHANGELOG
All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## Unreleased

### Changed

* Change license from GPLv3 (with an EPICS module loading exception) to LGPLv3, to match PSI's require.
* Rename the require library to `require3`: it is now built as `librequire3` with `require3.dbd`,
  and a custom require location is read from `require3_DIR` instead of `require_DIR`.

### Removed

* Remove legacy reference to EPICS version (`$EPICSVERSION`)

### Fixed

* Fix support for macOS by building real dylibs instead of bundles

## [6.0.0]

### Added

* Add support for lldb as debugger.
* Add `--debugger` and `--debugger-args` arguments for `iocsh`.
* Add `--iocname` argument for `iocsh`.
* Add `all` and `help` targets to `driver.makefile`.
* Add `Require-RtComponents` group PV to store the EPICS base and PVXS versions.

### Changed

* Switch to using softIocPVX in lieu of softIocPVA (new PVA stack).
* Module files are now installed based on `EPICS_MODULE_PATH`.
* Module libraries are installed in standard directory `/lib`.
* Rework internal logic for loading modules (see [24d41905](https://gitlab.esss.lu.se/e3/e3-require/-/commit/24d41905d46ed4395e0822f2467b54d89437890f)).
* Change how debugging arguments work:
  ```sh
  $ iocsh --debugger gdb --debugger-args "args for gdb" st.cmd
  $ iocsh --debugger lldb --debugger-args "args for lldb" st.cmd
  $ iocsh --debugger valgrind --debugger-args "args for valgrind" st.cmd
  ```
* Dependencies should be linked using `USR_LIBS`, for example:
  ```
  USR_LIBS += asyn calc
  ```
* Improve debug messages.
* Improve error messages when modules fail to load.
* Rename the `requireVersion` PV to `Require-Version`. The version of the `require` module is no longer included in `LoadedModules`.
* Rename the `LoadedModules` group PV to `Require-LoadedModules`.
* Move `Labels`, `Modules` and `Versions` to internal.
* Update require's own build to use 100% EPICS base build rules instead of `driver.makefile`
  (which is now only for modules that are built with require).
* Replace custom `dbLoadTemplate` with the one supplied by EPICS base.
  Note: double quotes (`"`) must now be used when specifying macros in substitutions files, e.g.:
  ```
  pattern { MACRO }
  { "value" }
  ```

### Removed

* Remove `--realtime` option from `iocsh`.
* Remove functions not used in production: `ld`, `libversionShow` and `pathAdd`.
* Remove license handling in driver.makefile. This should be provided by a package manager.
* Remove multi-version handling. This should be provided by a package manager.
* Remove `--gdb` from `iocsh`.
* Remove support for `poky-i7` architecture.
* Remove support for debug architecture.
* Remove support for `REQUIRED` variable.
* Remove dep file.
* Remove `STREAM_PROTO_PATH` variable.
* Remove `IOCNAME` environment variable in favour of `--iocname` argument for `iocsh`.
* Remove `ModuleVersions` PV.
* Remove `BaseVersion` PV; the EPICS base version is now provided by the `Require-RtComponents` group PV.
* Remove individual loaded module version PVs.

### Fixed

* Exit `iocsh` if file to run does not exist.
* Add trigger mapping on `LoadedModules` to silence QSRV2 warning.

## [5.1.1.post2]

### Added

* Add support for darwin-x86

## [5.1.1.post1]

### Fixed

* Add `MODULE_CONFIG` variable to include module-specific config file

### Removed

* Remove dbd rules for GPIB code
* Remove dbd rules for sequencer

## [5.1.1]
The require code was once separated on two repositories for customization. One
would be target for an NFS based distribution system while the other for conda
packages. As ESS decided to pursue an NFS solution much work was done on that
repository that was latter ported to this one. Five versions were released from
the NFS repository that are not here: 3.4.0, 3.4.1, 4.0.0, 5.0.0 and 5.1.0. Some work
was done to synchronize both repositories for this release. The following
entries are a compilation of the entries from all of this versions.

### Added

* Allow for module-specific build rules (see: sequencer) to be installed and used within e3
* Automatically install LICENSE files with modules
* `afterInit` can now run commands of arbitrary length. Note: The syntax has changed from
  ```
  afterInit foo bar baz
  ```
  to
  ```
  afterInit 'foo bar baz'
  ```
* Add NTTable PV for module and version information as `LoadedModules`
* Arguments have been added to `iocsh.bash` to enable user to pass any debugger options to GDB and Valgrind.
* Autocompletion for `iocsh.bash` has been added
* Require will automatically build `.template` and `.substitutions` files into the common build directory instead of into the source Db path
* Add option to allow override of automatic addition of `iocInit` to generated startup script

### Changed

* Block module loading after iocInit has been invoked.
* Rewrite `iocsh` converting it from being a shell script to a python (3.6) script
  * Change the IOC shell to use both stdout and stderr (previously only stdout)
  * Change default prompt
  * Change fallback IOC-name (used when `IOCNAME` is not set)
  * Multiple argument changes; e.g.
    * Shortened argument for printing version and exit changed from `-v` to `-V`
    * Make running IOC as realtime or with debuggers mutually exclusive
    * Change how arguments are passed to `gdb` and `valgrind` (see help: `--help`)
* Replace `tclx` script to expand .dbd files with a python script
* The loop over `EPICSVERSION` in `driver.makefile` has been removed; various other cleanup has been performed.
* Improve output during IOC startup
* Rename `runScript` to `afterInit`
* Update PV-names to be ESS compliant, and remove VERSIONS PV
* Rename `iocsh.bash` to `iocsh`
* Add information about realtime option to usage
* Missing `REQUIRED` dependencies now cause the build to fail instead of providing a warning

### Removed

* Remove `loadIocsh` function, which was just a cover for `runScript`.
* Remove references to `INSTBASE`
* Remove from `iocsh`
  * Remove support for file extensions: `.so`, `.dbd`, `.db`, `.substitutions`, `.template`, `.iocsh`
  * Remove support for `nice`
  * Remove support for sequencer programs
  * Remove optional argument passing to `gdb`
* Remove ability to pass `args` to require (which have not been used within e3)
* Remove `require module,ifexists` option
* Remove `ARCH_FILTER` support; from now on, only `EXCLUDE_ARCHS` is used.
* Remove `IOCNAME:exit` PV. Stop loading `softIocExit.db` and now it's require that exposes the `BaseVersion` PV.
* Remove `<module>_TEMPLATES` in favour of `<module>_DB`
* Remove usage of `env.sh` - now there is a check only for seeing if the environment variable `$IOCNAME` is set
* Removed `iocsh_gdb.bash` and `iocsh_nice.bash`, both of whose functionality can be called via `iocsh.bash -dg` and `iocsh.bash -n`, respectively.

### Fixed

* Fix memory leaks on IOC exit
* Fix dirty terminal after IOC exit for some distributions
* Resolve `E3_CMD_TOP` when a startup script is being run with `iocsh` (previously expanded to just `.`)
* Fix truncated errorlog messages
* Fixed an issue where .template and .substitutions files with the same name would build incorrectly
* Fixed memory leak in `afterInit`
* Fixed issue where updated dependencies of substitution files did not retrigger a `.db` expansion.
  Note: `.db` expansion happens at build time, not at install time.
* `iocsh.bash --help` (and variants) no longer tries to load `env.sh`.
* `make build` will fail if any of the target architectures fail, not just the last one.
* Fixed issue where `.hpp` files were not installed correctly with `KEEP_HEADER_SUBDIRS`
* Fixed issue where consecutive builds might not track updated dependencies
* Fixed an issue related to buffering of data being written to a shared filesystem which produced garbled `.dep` files
* Fixed an issue where `iocshRegisterCommon()` was called when registering functions for modules as they are loaded. This had
  the effect of overwriting any functions that have the same name as a common one with their original one (e.g. `dbLoadTemplate`
  from `require`)
* Fixed issue where `make debug` would recompile a module.
* Fixed issue where `make install` would fail if you had not run `make build` first.
* Fix memory issues on the internal linked list
* Fix a number of memory leaks found by valgrind
* Fix duplicated entries in generated `.dep` files

## [3.3.0]

### Added

* Consistent with the philosophy of not requiring module version pinning, if one specifies a dependent
  module with e.g. `REQUIRED += asyn` then the latest version of asyn will be used. No version need
  to be specified.
* `iocsh.bash` will load `env.sh` at startup (which can be specified), which allows `IOCNAME` to be
  specified at startup
* Added the ability to install header files while preserving directory structure instead of flattening
  all header files into a single module/version/includes directory.
* A module developer can now install dbd files separate from the module dbd file by using `DBD_INSTALLS += file.dbd`.

### Fixed

* Ensures that lowercase module names are enforced consistently
* Vendor libraries are only installed at install time, not at build time
* Vendor libraries are uninstalled when `make uninstall` is run
* `iocsh.bash` now supports multiple directories being specified with the -l (local) flag as a source of loading modules

### Removed

* Removed all EPICS 3.\* and VxWorks code, as these are not to be supported at ESS.

## [3.2.0]

### Added
* Added `-dg`, `-dv` options to run gdb and valgrind using `iocsh.bash`
* If `IOCNAME` is defined, then it is used in the PV names set by require instead of `REQMOD:$(hostname)-$(pid)`.

### Fixed
* Fixed issue where a second user running `iocsh.bash` on a machine would be unable to create the temporary
  startup script


[6.0.0]: https://gitlab.esss.lu.se/e3/e3-require/-/compare/5.1.1.post2...6.0.0
[5.1.1.post2]: https://gitlab.esss.lu.se/e3/e3-require/-/compare/5.1.1.post1...5.1.1.post2
[5.1.1.post1]: https://gitlab.esss.lu.se/e3/e3-require/-/compare/5.1.1...5.1.1.post1
[5.1.1]: https://gitlab.esss.lu.se/e3/e3-require/-/compare/3.3.0...5.1.1
[3.3.0]: https://gitlab.esss.lu.se/e3/e3-require/-/compare/3.2.0...3.3.0
[3.2.0]: https://gitlab.esss.lu.se/e3/e3-require/-/tree/3.2.0

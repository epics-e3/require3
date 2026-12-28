// SPDX-License-Identifier: GPL-3.0-or-later
/*
 * Based on original work (runScript.c) by Dirk Zimoch, Paul Scherrer Institute
 * Modified by European Spallation Source ERIC
 *
 * Backward compatible alias for the afterIocRunning command, which is part of
 * EPICS base since 7.0.10.
 */

#include <epicsExport.h>
#include <epicsVersion.h>
#include <errlog.h>
#include <iocsh.h>

#if EPICS_VERSION_INT < VERSION_INT(7, 0, 10, 0)
#error "afterInit requires EPICS base 7.0.10 or later (or WITH_AFTERINIT=NO)"
#endif

static const iocshFuncDef afterInitDef = {
    "afterInit", 1,
    (const iocshArg *[]){
        &(iocshArg){"command (before iocInit)", iocshArgString},
    },
    "Alias for afterIocRunning, kept for backward compatibility.\n"};

static void afterInitFunc(const iocshArgBuf *args) {
  /* Call the function directly instead of using iocshCmd(), which would parse
   * the command line (quotes, escapes and macros) a second time. */
  const iocshCmdDef *cmd = iocshFindCommand("afterIocRunning");

  if (!cmd) {
    errlogPrintf("afterInit: afterIocRunning command not found\n");
    return;
  }
  cmd->func(args);
}

static void afterInitRegister(void) {
  static int firstTime = 1;
  if (firstTime) {
    firstTime = 0;
    iocshRegister(&afterInitDef, afterInitFunc);
  }
}
epicsExportRegistrar(afterInitRegister);

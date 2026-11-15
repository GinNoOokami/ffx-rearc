#ifndef SIFRPC_H
#define SIFRPC_H

/*
 * EE-side SIF RPC (libkernl, SDK 2.3.x). Only what FFX is shown to use.
 *
 * sceSifInitRpc calls sceSifInitCmd and installs the RPC command handlers.
 */

void sceSifInitRpc(unsigned int mode); /* 0x2FA948 */

#endif

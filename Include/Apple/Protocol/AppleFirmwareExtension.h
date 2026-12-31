/** @file
  Apple Firmware Extension protocol.

  Copyright (c) 2026-2027, ilikesn0w. All rights reserved.
  SPDX-License-Identifier: BSD-3-Clause
**/

#ifndef APPLE_FIRMWARE_EXTENSION_H
#define APPLE_FIRMWARE_EXTENSION_H

/**
  Apple Firmware Extension protocol GUID.
  C21C44EA-489D-4EEF-9169-B6118D3DA846
**/
#define APPLE_FIRMWARE_EXTENSION_PROTOCOL_GUID \
  { 0xC21C44EA, 0x489D, 0x4EEF,     \
     { 0x91, 0x69, 0xB6, 0x11, 0x8D, 0x3D, 0xA8, 0x46 }}

/**
  Apple Firmware Extension protocol revision.
**/
#define APPLE_FIRMWARE_EXTENSION_PROTOCOL_REVISION  100

typedef
EFI_STATUS
(EFIAPI *APPLE_FIRMWARE_EXTENSION_LOAD_EXTENSION)(
  IN EFI_HANDLE   Handle,
  IN CONST CHAR16 *ExtensionPath,
  IN BOOLEAN      VerifyExtensionSignature
  );

typedef struct {
  UINTN                            Revision;
  APPLE_FIRMWARE_EXTENSION_LOAD    LoadExtension;
} APPLE_FIRMWARE_EXTENSION_PROTOCOL;

extern EFI_GUID  gAppleFirmwareExtensionProtocolGuid;

#endif // APPLE_FIRMWARE_EXTENSION_H

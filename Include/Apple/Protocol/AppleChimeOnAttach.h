/** @file
  Apple Chime On Attach protocol.

  Copyright (c) 2026, ilikesn0w. All rights reserved.
  SPDX-License-Identifier: BSD-3-Clause
**/

#ifndef APPLE_CHIME_ON_ATTACH_H
#define APPLE_CHIME_ON_ATTACH_H

/**
  Apple Chime On Attach protocol GUID.
  8547C803-9164-47B1-90BD-C2345D5DFBEF
**/
#define APPLE_CHIME_ON_ATTACH_PROTOCOL_GUID \
  { 0x8547C803, 0x9164, 0x47B1,     \
     { 0x90, 0xBD, 0xC2, 0x34, 0x5D, 0x5D, 0xFB, 0xEF }}

/**
  Apple Chime On Attach protocol revision.
**/
#define APPLE_CHIME_ON_ATTACH_PROTOCOL_REVISION  0x00010001

/**
  Play chime.

  @retval TODO
**/
typedef
EFI_STATUS
(EFIAPI *APPLE_CHIME_ON_ATTACH_PLAY_CHIME)(
  VOID
  );

/**
  Apple Chime On Attach protocol instance.
**/
typedef struct {
  UINTN                               Revision;
  BOOLEAN                             UnkBool0;
  APPLE_CHIME_ON_ATTACH_PLAY_CHIME    PlayChime;
  BOOLEAN                             UnkBool1;
} APPLE_CHIME_ON_ATTACH_PROTOCOL;

extern EFI_GUID  gAppleChimeOnAttachProtocolGuid;

#endif // APPLE_CHIME_ON_ATTACH_H

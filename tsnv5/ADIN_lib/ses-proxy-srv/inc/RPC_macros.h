/*
*  Copyright (c) 2020 - 2023 Analog Devices, Inc. All Rights Reserved.
*
*  This software is proprietary and confidential to Analog Devices, Inc.
*  and its licensors.
*
*/

#ifndef __RPC_MACROS_H__
#define __RPC_MACROS_H__

#include <stdint.h>
#include <string.h>
#include <endian.h>

#define RPC_MAC_LENGTH          (6)
#define RPC_BYTE_SIZE           (1)
#define RPC_BYTE_ARRAY_128_SIZE (16)
#define RPC_BYTE_ARRAY_256_SIZE (32)

// RPC Proxy, Client side header file
//
//   This file is only used on the client

//-------------------------------------------------------
// Message creation helper functions
static inline void PutMac(const uint8_t* macAddrs_p,
                          uint8_t** requestMsg_pp,
                          int32_t* requestSize_p)
{
  memcpy(*requestMsg_pp, macAddrs_p, RPC_MAC_LENGTH);
  *requestMsg_pp += RPC_MAC_LENGTH;
  *requestSize_p += RPC_MAC_LENGTH;
}

static inline void Put8(uint8_t c,
                        uint8_t** requestMsg_pp,
                        int32_t* requestSize_p)
{
  **requestMsg_pp = c;
  *requestMsg_pp += RPC_BYTE_SIZE;
  *requestSize_p += RPC_BYTE_SIZE;
}

static inline void Put16(uint16_t s,
                         uint8_t** requestMsg_pp,
                         int32_t* requestSize_p)
{
  uint8_t* u8_p = *requestMsg_pp;
  uint16_t var = htole16(s);

  memcpy(u8_p, &var, sizeof(uint16_t));

  *requestMsg_pp += sizeof(uint16_t);
  *requestSize_p += sizeof(uint16_t);
}

static inline void Put32(uint32_t l,
                         uint8_t** requestMsg_pp,
                         int32_t* requestSize_p)
{
  uint8_t* u8_p = *requestMsg_pp;
  uint32_t var = htole32(l);

  memcpy(u8_p, &var, sizeof(uint32_t));

  *requestMsg_pp += sizeof(uint32_t);
  *requestSize_p += sizeof(uint32_t);
}

static inline void Put64(uint64_t ll,
                         uint8_t** requestMsg_pp,
                         int32_t* requestSize_p)
{
  uint8_t* u8_p = *requestMsg_pp;
  uint64_t var = htole64(ll);

  memcpy(u8_p, &var, sizeof(uint64_t));

  *requestMsg_pp += sizeof(uint64_t);
  *requestSize_p += sizeof(uint64_t);
}

static inline void PutPad8(uint8_t** requestMsg_pp, int32_t* requestSize_p)
{
  **requestMsg_pp = 0;
  *requestMsg_pp += RPC_BYTE_SIZE;
  *requestSize_p += RPC_BYTE_SIZE;
}

static inline void PutPad16(uint8_t** requestMsg_pp, int32_t* requestSize_p)
{
  uint8_t* u8_p = *requestMsg_pp;

  memset(u8_p, 0, sizeof(uint16_t));

  *requestMsg_pp += sizeof(uint16_t);
  *requestSize_p += sizeof(uint16_t);
}

static inline void PutB128(uint8_t* ba128_p,
                           uint8_t** requestMsg_pp,
                           int32_t* requestSize_p)
{
  // 16 byte array (128 bits)
  memcpy(*requestMsg_pp, ba128_p, RPC_BYTE_ARRAY_128_SIZE);
  *requestMsg_pp += RPC_BYTE_ARRAY_128_SIZE;
  *requestSize_p += RPC_BYTE_ARRAY_128_SIZE;
}

static inline void PutB256(uint8_t* ba256_p,
                           uint8_t** requestMsg_pp,
                           int32_t* requestSize_p)
{
  // 32 byte array (256 bits)
  memcpy(*requestMsg_pp, ba256_p, RPC_BYTE_ARRAY_256_SIZE);
  *requestMsg_pp += RPC_BYTE_ARRAY_256_SIZE;
  *requestSize_p += RPC_BYTE_ARRAY_256_SIZE;
}

static inline void PutBv(void* bv_p, int32_t len,
                         uint8_t** requestMsg_pp,
                         int32_t* requestSize_p)
{
  // variable length byte array or a struct,
  //     First 32 bits of message data are length
  //     packing, endianess, etc. are not direclty managed here
  //     this code treats this as an array of bytes
  Put32((uint32_t)len, requestMsg_pp, requestSize_p);
  memcpy(*requestMsg_pp, bv_p, (uint32_t)len);
  *requestMsg_pp += len;
  *requestSize_p += len;
}

static inline uint16_t Pull16(uint8_t** responseMsg_pp)
{
  uint16_t s;
  uint16_t rv;

  memcpy(&s, *responseMsg_pp, 2);
  rv = le16toh(s);
  *responseMsg_pp += sizeof(uint16_t);

  return rv;
}

static inline uint32_t Pull32(uint8_t** responseMsg_pp)
{
  uint32_t l;
  uint32_t rv;

  memcpy(&l, *responseMsg_pp, 4);
  rv = le32toh(l);
  *responseMsg_pp += sizeof(uint32_t);

  return rv;
}

static inline uint64_t Pull64(uint8_t** responseMsg_pp)
{
  uint64_t ll;
  uint64_t rv;

  memcpy(&ll, *responseMsg_pp, 8);
  rv = le64toh(ll);
  *responseMsg_pp += sizeof(uint64_t);

  return rv;
}

#endif  // __RPC_MACROS_H__

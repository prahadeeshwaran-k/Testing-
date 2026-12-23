/*
* Copyright (c) 2025 Analog Devices, Inc. All Rights Reserved.
*
* This software is proprietary and confidential to Analog Devices, Inc. and
* its licensors.
*/

/* Exclusionary ifdef */
#ifndef SES_MESSAGE_ELEMENT_H_
#define SES_MESSAGE_ELEMENT_H_

// Includes *******************************************************************
#include <stdint.h>

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************
/* Message element descriptor */
typedef struct SES_messageElement_t {
  uint16_t length;
  void *data_p;
  struct SES_messageElement_t *next_p;
} SES_messageElement_t;


// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// End Macros, typedefs, enums ************************************************

// Global Variables (externs, globals, static globals) ************************
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// End Global Variables *******************************************************

// Functions ******************************************************************

#ifndef SES_NO_INLINE
/**
* Find the last element in a message element chain
*
* head_p         -- head element of message element chain
*
* return  Pointer to last message element in the given chain
*/
static inline SES_messageElement_t
  *SES_GetLastChainElement(SES_messageElement_t *head_p)
{
  SES_messageElement_t *current_p = head_p;

  while (current_p->next_p) {
    current_p = current_p->next_p;
  }

  return current_p;
}


/**
 * Compute the length of all elements of the given message element chain
 *
 * head_p         -- head element of message element chain
 *
 * return  Sum of the lengths of the message elements in the chain
 */
static inline uint16_t SES_GetElementChainLength(SES_messageElement_t *head_p)
{
  SES_messageElement_t *current_p = head_p;
  uint16_t length = 0;

  while (current_p) {
    length += current_p->length;
    current_p = current_p->next_p;
  }

  return length;
}

#endif

// End Functions **************************************************************

#endif /* SES_MESSAGE_ELEMENT_H_ */

/*
 * nova_fonte.h
 *
 *  Created on: Nov 21, 2026
 *      Author: iuryg
 */

#ifndef INC_NOVA_FONTE_H_
#define INC_NOVA_FONTE_H_

#include "stdint.h"

extern const uint8_t FreeSerif20pt_Bitmaps[];

void Desenhar_Palavra(int x, int y, char texto[], int cor_texto);

#endif /* INC_NOVA_FONTE_H_ */

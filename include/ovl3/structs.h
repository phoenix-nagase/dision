#ifndef OVL3_STRUCTS_H
#define OVL3_STRUCTS_H

/* Structures of overlay 3 (ACE.BPB entry 3) only;
   shared ones are in include/structs.h. */

#include "../structs.h"

typedef struct {
    short u00;          
    short u02;          
    short u04;          
    short u06;          
    char pad08[4];      
    unsigned char c0C;  
    unsigned char c0D;  
    unsigned char c0E;  
    unsigned char c0F;  
    int f10;            
    char pad14[0x190];  
    short h[100];       
    unsigned char b[100]; 
    int f2D0;           
    int f2D4;           
    unsigned char f2D8; 
    int f2DC;           
    int f2E0;           
    int f2E4;           
} St_8011B328;

typedef struct {
    unsigned char a;
    unsigned char pad1;
    short b;
    short c;
    short d[3];
    short e;
} Ent8011D474;

typedef struct {
    unsigned char pad0[4];
    int x4;
    unsigned char pad8[2];
    unsigned char state;
    unsigned char padB;
    int count;
    unsigned char idx;
    unsigned char pad11;
    Ent8011D474 ent[2][5];
    unsigned char pad9E;
    unsigned char row;
} Obj8011D474;

#endif /* OVL3_STRUCTS_H */

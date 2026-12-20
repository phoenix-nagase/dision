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

struct S_800BD054_sub {
    unsigned char a;
    unsigned char pad;
    short b;
    short c;
    short d[4];
};

struct S_800BD054 {
    unsigned char f0;
    unsigned char f1;
    unsigned char pad2[2];
    int f4;
    short f8;
    unsigned char fA;
    unsigned char padB;
    int fC;
    unsigned char f10;
    unsigned char pad11;
    struct S_800BD054_sub sub[2][5];
    unsigned char f9E;
    unsigned char f9F;
    unsigned char fA0;
    unsigned char fA1;
    unsigned char arr[2][20];
    unsigned char padCA[2];
    int fCC;
    int fD0;
    int fD4;
};

typedef struct {
    int state;
    char pad4[0x40];
    short s[8];
    int f54, f58, f5C;
    u_long *f60, *f64;
} Ovl3State;

#endif /* OVL3_STRUCTS_H */

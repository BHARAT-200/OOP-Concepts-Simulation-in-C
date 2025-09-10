/* oops_in_c.h */
#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <errno.h>

typedef unsigned char int8;
typedef unsigned short int int16;
typedef unsigned int int32;
typedef unsigned long long int int64;
typedef struct s_string * (*method)(struct s_string*);
typedef void thisptr;


#define $1 (int8 *)
#define $2 (int16)
#define $4 (int32)
#define $8 (int64)
#define $c (char *)
#define $i (int)
#define $(x)    _this = (x); (x)

// Encapsulation – Bundling data (length, data[]) and behavior (concat) in one struct.
typedef struct s_string{
    method concat;
    int8 length;
    int8 data[];
} String;

typedef struct s_string_child {  // Single-level inheritance – StringChild points to a parent String to reuse its fields and methods.
    String *parent;
    int8 length;
    int8 data[];
} StringChild;


thisptr *_this;  // this pointer – _this macro mimics the this keyword inside methods.
void printstr_child(StringChild *child);
String * concat_(String*);  // Methods – Function pointers like concat act as object methods.

// Constructor / Initialization – mkstring and mkstring_child allocate and initialize objects.
String * mkstring(int8*);  // Constructor for parent
StringChild * mkstring_child(String * parent, int8 * child_data); // Constructor for child(String * parent, int8 flag)

void printstr(String*);
int main(int,char**);
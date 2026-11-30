#ifndef HLX_HASHLINK_V7_H
#define HLX_HASHLINK_V7_H

#include <stdbool.h>

/* HashLink structure layouts: bytecode v7, mirroring hashlink d29f1b68 + 32b48a29. Field
 * order must track upstream exactly - every live hl_code read is an offset into this struct.
 * raw_data/raw_size/bytes_size are in-memory only; the bytecode stream never carries them. */

typedef struct hlx_v7_hl_type hlx_v7_hl_type_t;
typedef struct hlx_v7_hl_type_obj hlx_v7_hl_type_obj_t;
typedef struct hlx_v7_hl_type_fun hlx_v7_hl_type_fun_t;
typedef struct hlx_v7_hl_type_enum hlx_v7_hl_type_enum_t;
typedef struct hlx_v7_hl_type_virtual hlx_v7_hl_type_virtual_t;

struct hlx_v7_hl_type {
    int kind;
    union {
        const unsigned char *abs_name;
        hlx_v7_hl_type_fun_t *fun;
        hlx_v7_hl_type_obj_t *obj;
        hlx_v7_hl_type_enum_t *tenum;
        hlx_v7_hl_type_virtual_t *virt;
        hlx_v7_hl_type_t *tparam;
    };
    void **vobj_table;
    unsigned int *mark_bits;
};

typedef struct {
    const unsigned char *name;
    int nparams;
    hlx_v7_hl_type_t **params;
    int size;
    bool hasptr;
    int *offsets;
    const unsigned char **pnames;
} hlx_v7_hl_enum_construct_t;

typedef struct {
    int op;
    int p1;
    int p2;
    int p3;
    int *extra;
} hlx_v7_hl_opcode_t;

typedef struct hlx_v7_hl_function hlx_v7_hl_function_t;

struct hlx_v7_hl_function {
    int findex;
    int nregs;
    int nops;
    int ref;
    int nassigns;
    hlx_v7_hl_type_t *type;
    hlx_v7_hl_type_t **regs;
    hlx_v7_hl_opcode_t *ops;
    int *debug;
    int *assigns;
    hlx_v7_hl_type_obj_t *obj;
    union {
        const unsigned char *name;
        hlx_v7_hl_function_t *ref;
    } field;
};

typedef struct {
    const char *lib;
    const char *name;
    hlx_v7_hl_type_t *t;
    int findex;
} hlx_v7_hl_native_t;

typedef struct {
    int global;
    int nfields;
    int *fields;
} hlx_v7_hl_constant_t;

typedef struct hlx_v7_hl_alloc_block hlx_v7_hl_alloc_block_t;
typedef struct {
    hlx_v7_hl_alloc_block_t *cur;
} hlx_v7_hl_alloc_t;

typedef struct {
    int version;
    int file_size;
    unsigned char build_id[16];
    unsigned char *raw_data;
    int raw_size;
    int nints;
    int nfloats;
    int nstrings;
    int nbytes;
    int bytes_size;
    int ntypes;
    int nglobals;
    int nnatives;
    int nfunctions;
    int nconstants;
    int entrypoint;
    int ndebugfiles;
    bool hasdebug;
    int *ints;
    double *floats;
    char **strings;
    int *strings_lens;
    char *bytes;
    int *bytes_pos;
    char **debugfiles;
    int *debugfiles_lens;
    void **ustrings;
    hlx_v7_hl_type_t **types;
    int *types_vslots;
    hlx_v7_hl_type_t **globals;
    hlx_v7_hl_native_t *natives;
    hlx_v7_hl_function_t *functions;
    int *lnames;
    hlx_v7_hl_constant_t *constants;
    hlx_v7_hl_alloc_t alloc;
    hlx_v7_hl_alloc_t falloc;
} hlx_v7_hl_code_t;

#endif /* HLX_HASHLINK_V7_H */

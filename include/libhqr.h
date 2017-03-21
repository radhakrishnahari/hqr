/*
 * Copyright (c) 2010      The University of Tennessee and The University
 *                         of Tennessee Research Foundation.  All rights
 *                         reserved.
 *
 * @precisions normal z -> z c d s
 *
 */
#ifndef _LIBHQR_H_
#define _LIBHQR_H_

#undef BEGIN_C_DECLS
#undef END_C_DECLS
#if defined(c_plusplus) || defined(__cplusplus)
# define BEGIN_C_DECLS extern "C" {
# define END_C_DECLS }
#else
#define BEGIN_C_DECLS          /* empty */
#define END_C_DECLS            /* empty */
#endif

BEGIN_C_DECLS

static inline int libhqr_imin(int a, int b){
  return (a > b) ? b : a;
}

static inline int libhqr_imax(int a, int b){
  return (a > b) ? a : b;
}

static inline int libhqr_iceil(int a, int b){
  return (a + b - 1) / b;
}

/*
 * LIBHQR_KILLED_BY_TS needs to be set to 0 for all variant of QR
 * factorization to distinguish TT kernels from TS kernels in jdf
 */
typedef enum libhqr_type_ {
    LIBHQR_KILLED_BY_TS        = 0,
    LIBHQR_KILLED_BY_LOCALTREE = 1,
    LIBHQR_KILLED_BY_DOMINO    = 2,
    LIBHQR_KILLED_BY_DISTTREE  = 3,
} libhqr_type_e;

typedef enum libhqr_tree_ {
    LIBHQR_FLAT_TREE      = 0,
    LIBHQR_GREEDY_TREE    = 1,
    LIBHQR_FIBONACCI_TREE = 2,
    LIBHQR_BINARY_TREE    = 3,
    LIBHQR_GREEDY1P_TREE  = 4,
} libqr_tree_e;

typedef enum libhqr_typefacto_ {
  LIBHQR_QR = 0,
  LIBHQR_LQ = 1,
} libhqr_typefacto_e;

typedef struct libhqr_tiledesc_s{
  int mt;
  int nt;
  int nodes;
  int p;
} libhqr_tiledesc_t;


typedef struct libhqr_file_tile_s{
  struct libhqr_file_tile_s *prev;
  struct libhqr_file_tile_s *next;
  int numero;
}libhqr_file_tile_t;


struct libhqr_tree_s;
typedef struct libhqr_tree_s libhqr_tree_t;

typedef struct libhqr_context_s libhqr_context_t;

struct libhqr_tree_s {
    /**
     * getnbgeqrf
     *    @param[in] arg  arguments specific to the reduction tree used
     *    @param[in] k    Factorization step
     *
     * @return The number of geqrt applied to the panel k
     */
    int (*getnbgeqrf)( const libhqr_tree_t *arg, int k );

    /**
     * getm:
     *    @param[in] arg  arguments specific to the reduction tree used
     *    @param[in] k    Factorization step
     *    @param[in] i    Index of the geqrt applied on the panel k
     *
     * @return The row index of the i-th geqrt applied on the panel k
     */
    int (*getm)( const libhqr_tree_t *arg, int k, int i );

    /**
     * geti:
     *    @param[in] arg  arguments specific to the reduction tree used
     *    @param[in] k    Factorization step
     *    @param[in] m    Row index where a geqrt is applied on panel k
     *
     *  @returns the index in the list of geqrt applied to panel k
     */
    int (*geti)( const libhqr_tree_t *qrtree, int k, int m );
    /**
     * gettype:
     *    @param[in] arg  arguments specific to the reduction tree used
     *    @param[in] k    Factorization step
     *    @param[in] m    Row index of the one we request the type
     *
     *  @returns The type of kernel used to kill the row m at step k:
     *           - 0  if it is a TS kernel
     *           - >0 otherwise. (TT kernel)
     */
    int (*gettype)( const libhqr_tree_t *qrtree, int k, int m );
    /**
     * currpiv
     *    @param[in] arg  arguments specific to the reduction tree used
     *    @param[in] k    Factorization step
     *    @param[in] m    line you want to eliminate
     *
     *  @return The index of the row annihilating the row m at step k
     */
    int (*currpiv)( const libhqr_tree_t *qrtree, int k, int m );
    /**
     * nextpiv
     *    @param[in] arg  arguments specific to the reduction tree used
     *    @param[in] k    Factorization step
     *    @param[in] p    line currently used as an annihilator to kill the row m at step k
     *    @param[in] m    line actually annihilated by the row p at step k. (k < m <= MT)
     *          m = MT to find the first time p is used as an annihilator during step k
     *
     *  @return the next line that the row p will kill during step k
     *          desc->mt if p will never be used again as an annihilator.
     */
    int (*nextpiv)(const libhqr_tree_t *qrtree, int k, int p, int m);
    /**
     * prevpiv
     *    @param[in] arg  arguments specific to the reduction tree used
     *    @param[in] k    Factorization step
     *    @param[in] p    line currently used as an annihilator to kill the row m at step k
     *    @param[in] m    line actually annihilated by the row p at step k. (k < m <= MT)
     *          m = p to find the last time p has been used as an annihilator during step k
     *
     *  @return the previous line killed by the row p during step k
     *          desc->mt if p has never been used before as an annihilator.
     */
    int (*prevpiv)(const libhqr_tree_t *qrtree, int k, int p, int m);

    /** Descriptor infos associated to the factorization */
    int mt;
    int nt;
    /** Size of the domain where TS kernels are applied */
    int a;
    /** Size of highest level tree (distributed one) */
    int p;
    void *args;
};

int  libhqr_systolic_init( libhqr_tree_t *qrtree,
                            libhqr_typefacto_e trans, libhqr_tiledesc_t *A,
                            int p, int q );
void libhqr_systolic_finalize( libhqr_tree_t *qrtree );

int  libhqr_svd_init( libhqr_tree_t *qrtree,
                       libhqr_typefacto_e trans, libhqr_tiledesc_t *A,
                       int type_hlvl, int p, int nbcores_per_node, int ratio );

int  libhqr_hqr_init( libhqr_tree_t *qrtree,
                       libhqr_typefacto_e trans, libhqr_tiledesc_t *A,
                       int type_llvl, int type_hlvl,
                       int a, int p, int domino, int tsrr );
void libhqr_hqr_finalize( libhqr_tree_t *qrtree );




/*
 * functions for manipulate file
 */

libhqr_file_tile_t *libhqr_file_tile_new (void);
void libhqr_file_tile_post (libhqr_file_tile_t ** file_tile,int numero);
int libhqr_file_tile_get (libhqr_file_tile_t ** file_tile);
void libhqr_file_tile_delete (libhqr_file_tile_t ** file_tile);


/*
 * function for treewalk
 */

void libhqr_treewalk(libhqr_tree_t *qrtree,int k);


/*
 * Debugging functions
 */
int  libhqr_tree_check        ( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree );
void libhqr_tree_print_dag    ( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree, char *filename );
void libhqr_tree_print_type   ( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree );
void libhqr_tree_print_pivot  ( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree );
void libhqr_tree_print_nbgeqrt( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree );
void libhqr_tree_print_perm   ( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree, int *perm );
void libhqr_tree_print_next_k ( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree, int k );
void libhqr_tree_print_prev_k ( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree, int k );
void libhqr_tree_print_geqrt_k( libhqr_tiledesc_t *A, libhqr_tree_t *qrtree, int k );

END_C_DECLS

#endif /* _LIBHQR_H_ */

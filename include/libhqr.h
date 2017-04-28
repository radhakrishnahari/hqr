/**
 *
 * @file libhqr.h
 *
 * @copyright 2010-2017 The University of Tennessee and The University
 *                      of Tennessee Research Foundation.  All rights
 *                      reserved.
 *
 * @copyright 2012-2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
 *                      Univ. Bordeaux. All rights reserved.
 *
 * @version 1.0.0
 * @author Raphael Boucherie
 * @author Mathieu Faverge
 * @date 2017-03-21
 *
 */
#ifndef _LIBHQR_H_
#define _LIBHQR_H_

#include <stdio.h>
#include "libhqr_common.h"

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

/**
 * @brief Define which tree level the tile belongs to.
 *
 * Four levels of trees are available:
 *   - The top one (LIBHQR_KILLED_BY_DISTTREE) is meant to be the communication
 *     tree, and should be of size the number of nodes per panel
 *   - The middle one (LIBHQR_KILLED_BY_LOCALTREE) is meant to create parallelism
 *     within a single node between local tiles
 *   - LIBHQR_KILLED_BY_TS is the lowest level tree that is used to keep a high
 *     efficiency kernels within each node.
 *   - LIBHQR_KILLED_BY_DOMINO is the connection tree between the distributed and
 *     the local trees in order to generate a better pipeline for tall and skinny
 *     matrices.
 *
 * @remark LIBHQR_KILLED_BY_TS needs to be 0 for all variant of QR
 * factorizations in order to distinguish TT kernels from TS kernels in
 * compuations
 *
 */
typedef enum libhqr_type_ {
    LIBHQR_KILLED_BY_TS        = 0,
    LIBHQR_KILLED_BY_LOCALTREE = 1,
    LIBHQR_KILLED_BY_DOMINO    = 2,
    LIBHQR_KILLED_BY_DISTTREE  = 3,
} libhqr_type_e;

/**
 * @brief Define the type of trees that can be used for the reduction.
 *
 * These are the kind of trees available for low-level reduction in shared
 * memory, or for high-level reduction in distributed memory. Note that all
 * kinds of trees are not available for both levels.
 */
typedef enum libhqr_tree_ {
    LIBHQR_FLAT_TREE      = 0,
    LIBHQR_GREEDY_TREE    = 1,
    LIBHQR_FIBONACCI_TREE = 2,
    LIBHQR_BINARY_TREE    = 3,
    LIBHQR_GREEDY1P_TREE  = 4,
} libqr_tree_e;

/**
 * @brief Define the type of factorization to apply: QR or LQ.
 */
typedef enum libhqr_typefacto_ {
    LIBHQR_QR = 0,     /**< QR factorization will be performed, and A shape is considered   */
    LIBHQR_LQ = 1,     /**< LQ factorization will be performed, and A^t shape is considered */
} libhqr_typefacto_e;

/**
 * @brief Minimal structure to define the shape of the matrix to factorize.
 */
typedef struct libhqr_tiledesc_s{
    int mt;            /**< The number of rows of tiles                             */
    int nt;            /**< The number of columns of tiles                          */
    int nodes;         /**< The number of nodes involved in the data distribution   */
    int p;             /**< The number of nodes per column in the data distribution */
} libhqr_tiledesc_t;


/**
 * @brief Minimal structure to stock the information for each tile
 */
typedef struct libhqr_tileinfo_s{
    int type;          /**< The type of the tile                             */
    int currpiv;       /**< Number of the time annihilating the current tile */
    int nextpiv;       /**< The next tile killed by the tile                 */
    int prevpiv;       /**< The previous tile killed by the tile             */
    int first_nextpiv; /**< The first next tile killed                       */
    int first_prevpiv; /**< The first previous tile killed                   */
} libhqr_tileinfo_t;

struct libhqr_tree_s;
typedef struct libhqr_tree_s libhqr_tree_t;

typedef struct libhqr_context_s libhqr_context_t;

/**
 * @brief Hierarchical tree structure for QR/LQ factorization like kernels.
 */
struct libhqr_tree_s {
    /**
     * @brief Return the number of geqrt/gelqt kernels in the column/row k
     * @param[in] arg  arguments specific to the reduction tree used
     * @param[in] k    Factorization step
     * @return The number of geqrt applied to the panel k
     */
    int (*getnbgeqrf)( const libhqr_tree_t *arg, int k );

    /**
     * @brief Compute the row/column index of the i^th geqrt/gelqt kernel in the
     * column/row k
     * @param[in] arg  arguments specific to the reduction tree used
     * @param[in] k    Factorization step
     * @param[in] i    Index of the geqrt applied on the panel k
     * @return The row index of the i-th geqrt applied on the panel k
     */
    int (*getm)( const libhqr_tree_t *arg, int k, int i );

    /**
     * @brief Compute the index of the row/column m in the list of geqrt/gelqt
     * kernels in the column/row k
     * @param[in] arg  arguments specific to the reduction tree used
     * @param[in] k    Factorization step
     * @param[in] m    Row index where a geqrt is applied on panel k
     * @return the index in the list of geqrt applied to panel k
     */
    int (*geti)( const libhqr_tree_t *qrtree, int k, int m );
    /**
     * @brief Return the tree level the tile belongs to.
     * @param[in] arg  arguments specific to the reduction tree used
     * @param[in] k    Factorization step
     * @param[in] m    Row index of the one we request the type
     * @return The type of kernel used to kill the row m at step k:
     *         - 0  if it is a TS kernel
     *         - >0 otherwise. (TT kernel)
     */
    int (*gettype)( const libhqr_tree_t *qrtree, int k, int m );
    /**
     * @brief Return the row/column index of the pivot for m at the step k.
     * @param[in] arg  arguments specific to the reduction tree used
     * @param[in] k    Factorization step
     * @param[in] m    line you want to eliminate
     * @return The index of the row annihilating the row m at step k
     */
    int (*currpiv)( const libhqr_tree_t *qrtree, int k, int m );
    /**
     * @brief Return the next row/column index for which p is a pivot at the step k.
     * @param[in] arg  arguments specific to the reduction tree used
     * @param[in] k    Factorization step
     * @param[in] p    line currently used as an annihilator to kill the row m at step k
     * @param[in] m    line actually annihilated by the row p at step k. (k < m <= MT)
     *                 m = MT to find the first time p is used as an annihilator during step k
     *
     * @return the next line that the row p will kill during step k
     *         desc->mt if p will never be used again as an annihilator.
     */
    int (*nextpiv)(const libhqr_tree_t *qrtree, int k, int p, int m);
    /**
     * @brief Return the previous row/column index for which p is a pivot at the step k.
     * @param[in] arg  arguments specific to the reduction tree used
     * @param[in] k    Factorization step
     * @param[in] p    line currently used as an annihilator to kill the row m at step k
     * @param[in] m    line actually annihilated by the row p at step k. (k < m <= MT)
     *                 m = p to find the last time p has been used as an annihilator during step k
     *
     * @return the previous line killed by the row p during step k
     *         desc->mt if p has never been used before as an annihilator.
     */
    int (*prevpiv)(const libhqr_tree_t *qrtree, int k, int p, int m);

    int mt;     /**< Number of rows of tile A if QR factorization, and in A^t if LQ
                     factorization                                                   */
    int nt;     /**< Number of tile reflectors to compute. This is equal to
                     min(A->mt, A->nt)                                               */
    int a;      /**< Size of the local flat TS trees                                 */
    int p;      /**< Size of the highest level tree (distributed one), recommended
                     to be the number of process rows in the 2D-cyclic distribution  */
    int domino; /**< Enable the domino tree to connect high and low level trees
                     in T&S matrices                                                 */
    void *args; /**< Arguments of the qrtree structure (depends on the kind of
                     tree: hqr, systolic, svd, ...)                                  */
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


void libhqr_matrix_init(libhqr_tree_t *qrtree, const libhqr_tree_t *qrtree_init);
int rdmtx_gettype(const libhqr_tree_t *qrtree, int k, int m);
int rdmtx_currpiv(const libhqr_tree_t *qrtree, int k, int m);
int rdmtx_nextpiv(const libhqr_tree_t *qrtree, int k, int p, int m);
int rdmtx_prevpiv(const libhqr_tree_t *qrtree, int k, int p, int m);
void libhqr_matrix_finalize(libhqr_tree_t *qrtree);

/*
 * function for drawing the tree
 */

void libhqr_treewalk(const libhqr_tree_t *qrtree, int k, int *tiles);
void draw_rectangle(int k, int p, int m, int step_m, FILE *file);
void draw_lines(const libhqr_tree_t *qrtree, int k, int *tiles, int *step, FILE *file);
void draw_horizontal_line(int k, int p, int m, int step_p, int step_m, FILE *file);
void draw_vertical_line(int k, int p, int m, int step_m, FILE *file);
void libhqr_print_tree(const libhqr_tree_t *qrtree, libhqr_tiledesc_t *matrix);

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

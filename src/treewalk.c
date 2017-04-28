/**
 *
 * @file treewalk.c
 *
 * File for algorithm of treewalking.
 *
 * @copyright 2017 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
 *                 Univ. Bordeaux. All rights reserved.
 *
 * @version 1.0.0
 * @author Raphael Boucherie
 * @author Mathieu Faverge
 * @date 2017-03-21
 *
 */

#include "libhqr.h"
#include "libhqr_draw.h"
#include "libhqr_queue.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

/*
 * Common prameters to the 3 following functions:
 *    k     - Factorization step for the color
 *    p     - annihilator
 *    m     - tile eliminated
 *    file  - File where the lines are drawn
 *    tiles - table stocking the tiles
 */

void draw_horizontal_line(int k, int p, int m, int step_p, int step_m, FILE *file){
    int yp, ym;
    int x, xp, xm;

    /* Row of the tiles */
    ym = SIZE + SIZE * m;
    yp = SIZE + SIZE * p;

    /* Starting position of the tiles */
    xm = (SIZE + (SIZE / 4)) + SIZE * step_m;
    xp = (SIZE + (SIZE / 4)) + SIZE * step_p;

    /* Final position of the tiles */
    x = libhqr_imax(step_m, step_p) + 1;
    x = (SIZE + (SIZE / 4)) + SIZE * x;

    libhqr_drawline( xm, ym, x, ym, k, file );
    libhqr_drawline( xp, yp, x, yp, k, file );
}

void draw_vertical_line(int k, int p, int m, int step_m, FILE *file){
    int absciss, ym, yp;
    absciss = SIZE + SIZE * step_m;
    ym = SIZE + SIZE * m;
    yp = SIZE + SIZE * p;
    libhqr_drawline(absciss, ym, absciss, yp, k, file);
}

void draw_rectangle(int k, int p, int m, int step_m, FILE *file){
    int absciss, ordinate;
    absciss = ((SIZE * 3) /4) + SIZE * step_m;
    ordinate = ((SIZE * 3) /4) + SIZE * m;
    libhqr_drawTS(absciss, ordinate, WIDTH, HEIGHT, k, file);
    ordinate = ((SIZE * 3) /4) + SIZE * p;
    libhqr_drawTT(absciss, ordinate, WIDTH, HEIGHT, k, file);
}

void draw_lines(const libhqr_tree_t *qrtree, int k, int *tiles, int *step, FILE *file){
    int i, m, p, tmp;

    /* Get order for step k */
    libhqr_treewalk(qrtree, k, tiles);

    /* Draw lines */
    for(i = k; i < (qrtree->mt-1); i++){
        m = tiles[i];
        p = qrtree->currpiv(qrtree, k, m);

        draw_horizontal_line(k, p, m, step[p], step[m], file);

        tmp = libhqr_imax( step[p], step[m] ) + 1;
        step[m] = tmp;
        step[p] = tmp;
        draw_vertical_line(k, p, m, tmp, file);
    }
}

/****************************************************
 *   LIBHQR_TREEWALK
 ***************************************************/

/**
 *  libhqr_treewalk
 *
 * @param[in] arg
 *         Arguments specific to the reduction tree used
 *
 * @param[in] k
 *         Factorization step
 *
 * @param[in] tiles
 *         Table stocking the tiles and their step in the order they are killed
 *
 */
void libhqr_treewalk(const libhqr_tree_t *qrtree, int k, int *tiles)
{
    int tsid = -1, ttid = -1;
    int p = k;
    int pivot = k;
    int m = k;
    libhqr_queue_tile_t *tt = libhqr_queue_tile_new();
    libhqr_queue_tile_t *ts = libhqr_queue_tile_new();
    libhqr_queue_tile_push(&tt, k);

    while( tt )
    {
        /* Stack all elements killed on the way down */
        p = qrtree->prevpiv(qrtree, k, pivot, p);
        while( p != qrtree->mt ) {
            /* If it's a TS tile, or a TT at the bottom of the tree that kills noone */
            if( (qrtree->gettype(qrtree, k, p) == 0) ||
                (qrtree->prevpiv(qrtree, k, p, p) != qrtree->mt) )
            {
                libhqr_queue_tile_push(&tt,p);
                /* printf("PUSH TT: %d\n", p); */
            }
            libhqr_queue_tile_push(&ts, p);
            /* printf("PUSH TS: %d\n", p); */
            p = qrtree->prevpiv(qrtree, k, pivot, p);
            assert( p != -1 );
        }

        tsid = libhqr_queue_tile_head(&ts);
        ttid = libhqr_queue_tile_pop(&tt);

        /* Unstack all element killed by TS, or by TT and already discovered */
        while(tsid != -1 && tsid != ttid) {
            /* printf( "TS=%d, TT=%d\n", tsid, ttid ); */

            tsid = libhqr_queue_tile_pop(&ts);
            /* printf("POP TS: %d\n", tsid); */
            /* printf("Call function on (%d, %d)\n",
             qrtree->currpiv(qrtree, k, tsid), tsid ); */
            assert(m < (qrtree->mt-1));
            tiles[m] = tsid;
            m++;
            tsid = libhqr_queue_tile_head(&ts);
        }
        pivot = p = ttid;
    }

    assert(m  == (qrtree->mt-1));
    assert(ts == NULL);
    assert(tt == NULL);
}

/****************************************************
 *   LIBHQR_PRINT_TREE
 ***************************************************/

void libhqr_print_tree(const libhqr_tree_t *qrtree, libhqr_tiledesc_t *matrix){
    int maxMN, minMN, k, i, step_m;
    int *tiles;
    int *step;
    FILE *file;

    maxMN = libhqr_imax(matrix->mt, matrix->nt );
    minMN = libhqr_imin(matrix->mt, matrix->nt );

    tiles = (int*)malloc(maxMN*sizeof(int));
    memset( tiles, 0, maxMN*sizeof(int) );

    step = (int*) malloc( qrtree->mt * sizeof(int) );
    memset( step, 0, qrtree->mt * sizeof(int) );

    file = fopen("tree.svg","w+");
    libhqr_writeheader(file);
    for (k = 0; k < minMN; k++){
        /* Drawing the lines */
        draw_lines(qrtree, k, tiles, step, file);
        /* Drawing the rectangles */
        for (i = k + 1; i < maxMN; i++){
            draw_rectangle(k, qrtree->currpiv(qrtree, k, i), i, step[i], file);
        }
    }
    libhqr_writeend(file);
    fclose(file);
    free(tiles);
}

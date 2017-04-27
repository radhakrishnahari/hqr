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
 * Common prameters to the 2 following functions:
 *    k     - Factorization step for the color
 *    p     - annihilator
 *    m     - tile eliminated
 *    file  - File where the lines are drawn
 *    tiles - table stocking the tiles
 */

void draw_horizontal_line(int k, int p, int m, int *tiles, FILE *file){
    int y, ordinate1, ordinate2, absciss1, absciss2, absciss3, absciss4;
    ordinate1 =  SIZE + SIZE * m;
    ordinate2  = SIZE + SIZE * p;
    absciss1 = (SIZE + (SIZE / 4)) + SIZE * tiles[m];
    absciss3 = (SIZE + (SIZE / 4)) + SIZE * tiles[p];
    /* Increasing the step */
    y = libhqr_imax(tiles[m],  tiles[p]) + 1;
    tiles[m] = tiles[p] = y;
    absciss2 = (SIZE + (SIZE / 4)) + SIZE * tiles[m];
    absciss4 = (SIZE + (SIZE / 4)) + SIZE * tiles[p];
    libhqr_drawline( absciss1, ordinate1, absciss2, ordinate1, k, file);
    libhqr_drawline( absciss3, ordinate2, absciss4, ordinate2, k, file);
}

void draw_vertical_line(int k, int p, int m, int *tiles, FILE *file){
    int absciss, ordinate1, ordinate2;
    absciss = SIZE + SIZE * tiles[m];
    ordinate1 = SIZE + SIZE * m;
    ordinate2 = SIZE + SIZE * p;
    libhqr_drawline(absciss, ordinate1, absciss, ordinate2, k, file);
}

void draw_rectangle(int k, int p, int m, int *tiles, FILE *file){
    int absciss, ordinate;
    absciss = ((SIZE * 3) /4) + SIZE * tiles[m];
    ordinate = ((SIZE * 3) /4) + SIZE * m;
    libhqr_drawTS(absciss, ordinate, WIDTH, HEIGHT, k, file);
    ordinate = ((SIZE * 3) /4) + SIZE * p;
    libhqr_drawTT(absciss, ordinate, WIDTH, HEIGHT, k, file);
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
 *         Table stocking the tiles and their step
 *
 * @param[in] file
 *         File where the tree is drawn
 *
 */
void libhqr_treewalk(const libhqr_tree_t *qrtree, int k, int *tiles, FILE *file)
{
    int tsid = -1, ttid = -1;
    int p = k;
    int pivot = k;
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
            draw_horizontal_line(k, qrtree->currpiv(qrtree, k, tsid), tsid, tiles, file);
            draw_vertical_line(k, qrtree->currpiv(qrtree, k, tsid), tsid, tiles, file);
            tsid = libhqr_queue_tile_head(&ts);
        }
        pivot = p = ttid;
    }

    assert(ts == NULL);
    assert(tt == NULL);
}

/****************************************************
 *   LIBHQR_PRINT_TREE
 ***************************************************/

void libhqr_print_tree(const libhqr_tree_t *qrtree, libhqr_tiledesc_t *matrix){
    int maxMN, minMN, k, i;
    int *tiles;
    FILE *file;
    maxMN = libhqr_imax(matrix->mt, matrix->nt );
    minMN = libhqr_imin(matrix->mt, matrix->nt );
    tiles = (int*)malloc(maxMN*sizeof(int));
    memset( tiles, 0, maxMN*sizeof(int) );
    file = fopen("tree.svg","w+");
    libhqr_writeheader(file);
    for (k = 0; k < minMN; k++){
        /* Drawing the lines */
        libhqr_treewalk(qrtree, k, tiles, file);
        /* Drawing the rectangles */
        for (i = k + 1; i < maxMN; i++){
            draw_rectangle(k, qrtree->currpiv(qrtree, k, i), i, tiles, file);
        }
    }
    libhqr_writeend(file);
    fclose(file);
    free(tiles);
}

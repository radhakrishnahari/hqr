/**
 *
 * @file testing_pivgen.c
 *
 * Testing file for all combinations of trees.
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
#include "libhqr.h"
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char ** argv)
{
    libhqr_tree_t qrtree;
    libhqr_tiledesc_t matrix;
    int alltreel[] = { 0, 1, 2, 3, 4 };
    int alltreeh[] = { 0, 1, 2, 3, 4 };
    int allP[]     = { 3, 5, 7, 8 };
    int allA[]     = { 1, 2, 4, 7 };
    int allM[]     = { 1, 3, 4, 10, 17, 25, 128 };
    int allN[]     = { 1, 2, 5, 13, 26, 58 };
    int nbtreel = 4;
    int nbtreeh = 5;
    int nbP     = 4;
    int nbA     = 4;
    int nbM     = 7;
    int nbN     = 6;
    int rc, ret = 0;
    int nbnodes = 1;
    int P       = 1;
    int l, h, p, a, m, n, d, r;
    int done, todo;
    todo = 0;
    done = 0;

    /* HQR */
    todo += nbtreel * nbM * nbN * (2 * nbA - 1) * (1 +  2 * nbtreeh * nbP);
    /* systolic */
    todo +=  nbM * nbN * nbA * nbP;

    /*
     *
     * Tests for HQR code
     *
     */
    matrix.nodes = nbnodes;
    matrix.p = P;
    for( l=0; l<nbtreel; l++) {
      /* No High Level */
      h = 0; d = 0; p = -1;
      for( a=0; a<nbA; a++) {
	for( m=0; m<nbM; m++) {
	  matrix.mt = allM[m];
	  for( n=0; n<nbN; n++) {
	    matrix.nt = allN[n];
	    for( r=0; r<2; r++) {
	      if (r==1 && a==1)
		continue;

	      libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, alltreel[l], 0, allA[a], -1, 0, r );

	      rc = libhqr_tree_check( &matrix, &qrtree );
	      if (rc != 0) {
		fprintf(stderr, "-M %d -N %d --treel=%d --qr_a=%d --tsrr=%d                                   FAILED(%d)\n",
			allM[m], allN[n], alltreel[l], allA[a], r, rc);
		ret |= 1;
                libhqr_matrix_finalize( &qrtree );
                return 0;
	      }
	      libhqr_matrix_finalize( &qrtree );

	      done++;
	      printf("\r%6d / %6d", done, todo);
	    }
	  }
	}
      }
      /* With High level */
      matrix.nodes = nbnodes;
      for( d=0; d<2; d++) { /* Domino */
	if (d == 1 && alltreel[l] == LIBHQR_GREEDY1P_TREE)
	  continue;
	for( h=0; h<nbtreeh; h++) {
	  for( p=0; p<nbP; p++) {
	    matrix.p = allP[p];
	    for( a=0; a<nbA; a++) {
	      for( m=0; m<nbM; m++) {
		matrix.mt = allM[m];
		for( n=0; n<nbN; n++) {
		  matrix.nt = allN[n];
		  for( r=0; r<2; r++) {
		    if (r==1 && a==1)
		      continue;
		    libhqr_hqr_init( &qrtree, LIBHQR_QR, &matrix, alltreel[l], alltreeh[h], allA[a], allP[p], d, r);

		    rc = libhqr_tree_check( &matrix, &qrtree );
		    if (rc != 0) {
		      fprintf(stderr, "-M %d -N %d --treel=%d --qr_a=%d --tsrr=%d --qr_p=%d --treeh=%d --domino=%d  FAILED(%d)\n",
			      allM[m], allN[n], alltreel[l], allA[a], r, allP[p], alltreeh[h], d, rc);
		      ret |= 1;
		    }

		    libhqr_matrix_finalize( &qrtree );

		    done++;
		    printf("\r%6d / %6d", done, todo);
		  }
		}
	      }
	    }
	  }
	}
      }
    }

    /*
     *
     * Tests for systolic code
     *
     */
    /* With High level */
    for( p=0; p<nbP; p++) {
      matrix.p = allP[p];
      for( a=0; a<nbA; a++) {
	for( m=0; m<nbM; m++) {
	  matrix.mt = allM[m];
	  for( n=0; n<nbN; n++) {
	    matrix.nt = allN[n];
	    libhqr_systolic_init( &qrtree, LIBHQR_QR, &matrix, allA[a], allP[p]);

	    rc = libhqr_tree_check( &matrix, &qrtree );
	    if (rc != 0) {
	      fprintf(stderr, "systolic: -M %d -N %d --qr_a=%d --qr_p=%d    FAILED(%d)\n",
		      allM[m], allN[n], allA[a], allP[p], rc);
	      ret |= 1;
	    }

	    libhqr_systolic_finalize( &qrtree );

	    done++;
	    printf("\r%6d / %6d", done, todo);
	  }
	}
      }
    }

    if ( ret == 0 )
      return EXIT_SUCCESS;
    else {
      fprintf(stderr, "ret = %d\n", ret);
      return EXIT_FAILURE;
    }
}

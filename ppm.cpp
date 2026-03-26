#include <iostream>
#include <fstream>
#include <assert.h>
#include "ppm.h"

// Not declared in ppm.h
void readComments( FILE *stream ) {
 
    int c;

    while ( ( c = getc( stream ) ) != EOF ) { 

        if ( isspace( c ) ) {

            continue;

        }

        if ( c == '#' ) {

            while ((c = fgetc(stream)) != '\n' && c != EOF) {
            }

        } 
        else {

            ungetc(c, stream);
            break;

        }

    }

}

void readPPM( char *fileName, int **pixmap, PPMFile *metadata ) {

    std::cout << fileName << std::endl;

    FILE *stream = fopen( fileName, "r");
    if ( !stream ) {
        perror( "Failed to open ppm file." );
        exit( EXIT_FAILURE );
    }

    char magicNumber[3] = {0};
    int result = fscanf( stream, "%2s", magicNumber );
    assert( result == 1 );

    readComments( stream );

    result = fscanf( stream, "%d %d", &metadata->width, &metadata->height );
    assert( result == 2 );

    readComments( stream );

    result = fscanf( stream, "%d", &metadata->maxColor );
    assert( result == 1 );

    metadata->mapSize = ( metadata->width )*( metadata->height )*3;
    *pixmap = new int[ metadata->mapSize ];
    assert( *pixmap != nullptr );

    for ( int index=0; index<metadata->mapSize; index++ ) {

        assert( fscanf( stream, "%d", &( *pixmap )[ index ] ) == 1 );

    }

    fclose( stream );

}

void writePPM( char *fileName, uint8_t *pixMap, PPMFile *metadata ) {

    printf( "Writing %s\n", fileName );

    FILE *stream = fopen( fileName, "w" );

        fprintf( stream, "P3\n" );
        fprintf( stream, "# Created by Bob\n" );
        fprintf( stream, "%d %d\n", metadata->width, metadata->height );
        fprintf( stream, "%d\n", metadata->maxColor );

        for ( int index=0; index<metadata->mapSize; index++ ) {

            fprintf( stream, "%d\n", pixMap[ index ] );

        }

    fclose( stream );
    
}

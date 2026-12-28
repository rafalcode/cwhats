Cuases of errors.

Many are because of stray mistypings
#define GBUF 4;

notice the stray ; the error you get from this is bad. because it's in the preprocessor.

floating pount except .. that's because you are dividing by zero.

# renoc, renaming of files with odd characters.
I had trouble with files having
- besides this however are characters that bash has special significance for. There is one famous one, the space. It's so famous 
that any others are forgotten. Often spaces are turned into underscores. This has alwasy seemed adequate and is probably the first thing to do.
but whatr about the others? The excalamation mark can be dealt with cleanly enoug, but not he question mark. Bash takes exception to this
in the beginning I thought due to vfat filesystem, but actually it-s across the board really.

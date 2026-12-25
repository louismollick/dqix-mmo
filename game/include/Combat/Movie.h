#pragma once

struct Struct_020e57e0 { int unknown_0_[3]; }; // a movie's subtitles

/** One line of data/movie/movielist.bin. */
struct MovieEntry
{
    unsigned short id;
    int pName;
    const char* upperFile; // what each screen shows, or null
    const char* lowerFile;
    unsigned char isMusicStream;
    unsigned char isSoundReloaded;
    short music; // -1 for none
    unsigned int musicDelay; // in milliseconds
    MovieEntry* next;
};

/** Runs until the movie ends or the player skips it. The client draws it, from gMovie. */
void PlayMovie(const char* upperPath, const char* lowerPath, const MovieEntry* entry, bool isTitle, Struct_020e57e0* subtitles);

#pragma once

typedef struct video
{
	char *title, *author, *id, *duration;
} Video;

Video createVideo (const char *title, const char *author, const char *id,
                   const char *duration);
void printVideo (char *format, Video *videos, int numberOfVideos);
void freeVideo (Video *v);

#include "../include/utils.h"
#include "../include/video.h"
#include "../libs/curl.h"
#include "../libs/string.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define JSONVAR "ytInitialData = "

char *
queryNormalizer (char *query)
{
	char *norm = NULL;
	if (query != NULL && strlen (query) > 0)
	{
		static const char hex[] = "0123456789ABCDEF";
		size_t len = strlen (query);

		// Worst case every byte becomes %XX
		norm = (char *)calloc (len * 3 + 1, sizeof (char));

		// Spaces become '+', URL-safe characters stay as they are and every
		// other byte (including UTF-8 multibyte sequences) is percent-encoded
		for (size_t i = 0, k = 0; i < len; i++)
		{
			unsigned char c = (unsigned char)query[i];
			if (c == ' ')
			{
				norm[k++] = '+';
			}
			else if (isalnum (c) || c == '-' || c == '_' || c == '.' || c == '~')
			{
				norm[k++] = c;
			}
			else
			{
				norm[k++] = '%';
				norm[k++] = hex[c >> 4];
				norm[k++] = hex[c & 0x0F];
			}
		}
	}
	return norm;
}

char *
extractQueryJSON (char *youtubeurl)
{
	char *json = NULL;

	if (youtubeurl != NULL && strlen (youtubeurl) > 0)
	{
		char *htmlPage = downloadPage (youtubeurl);
		if (htmlPage != NULL && strlen (htmlPage) > 0)
		{
			char *jsonVar = strstr (htmlPage, JSONVAR);
			if (jsonVar != NULL)
			{
				jsonVar += strlen (JSONVAR);
			}
			if (jsonVar != NULL && strlen (jsonVar) > 0)
			{
				json = (char *)calloc (strlen (jsonVar) + 1, sizeof (char));
				strcpy (json, jsonVar);
			}
		}
		free (htmlPage);
	}
	return json;
}

int
checkNumber (char *num)
{
	int number = 0, charCheck = 1;

	if (num != NULL && strlen (num) > 0 && strlen (num) < 3)
	{
		for (int i = 0; i < strlen (num) && charCheck; i++)
		{
			if (!isdigit (num[i]))
			{
				charCheck--;
			}
		}

		number = (charCheck) ? atoi (num) : 0;
	}

	return number;
}

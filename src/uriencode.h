#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char* uri_encode(char* str)
{
  char* hex = "0123456789ABCDEF";
  int len = strlen(str);
  char* encoded = (char*)malloc(len * 3 + 1);
  if (!encoded)
  {
    return NULL;
  }

  char* p = encoded;
  for (int i = 0; i < len; i++)
  {
    unsigned char c = str[i];
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
    {
      *p++ = c;
    }
    else
    {
      *p++ = '%';
      *p++ = hex[c >> 4];
      *p++ = hex[c & 15];
    }
  }
  *p = '\0';
  return encoded;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 1024

void caesar_cipher(const char *input, char *output, int key, int encrypt)
{
  while (*input)
  {
    char ch = *input;
    if (ch >= 'A' && ch <= 'Z')
    {
      ch = (ch - 'A' + (encrypt ? key : 26 - key)) % 26 + 'A';
    }
    else if (ch >= 'a' && ch <= 'z')
    {
      ch = (ch - 'a' + (encrypt ? key : 26 - key)) % 26 + 'a';
    }
    *output++ = ch;
    input++;
  }
  *output = '\0';
}

void caesar_encrypt(const char *input, char *output, int key)
{
  caesar_cipher(input, output, key, 1);
}

void caesar_decrypt(const char *input, char *output, int key)
{
  caesar_cipher(input, output, key, 0);
}

int main(int argc, char *argv[])
{

  if (argc < 4)
  {
    printf("Usage: %s [-e | -d] <key> <message>\n", argv[0]);
    printf("  -e: Encrypt\n");
    printf("  -d: Decrypt\n");
    printf("  <key>: Integer shift value (e.g., 3)\n");
    printf("  <message>: The message to process (quote if it contains spaces)\n");
    return 1;
  }

  if (argv[1][0] != '-' || (argv[1][1] != 'e' && argv[1][1] != 'd'))
  {
    fprintf(stderr, "Invalid option: %s\n", argv[1]);
    return 1;
  }

  char mode = argv[1][1];

  for (size_t i = 0; i < strlen(argv[2]); i++)
  {
    if (!isdigit(argv[2][i]))
    {
      fprintf(stderr, "Key must be an integer\n");
      return 1;
    }
  }

  int key = atoi(argv[2]);

  if (key < 0 || key > 25)
  {
    fprintf(stderr, "Key must be between 0 and 25\n");
    return 1;
  }

  char message[MAX_MESSAGE_LENGTH] = {0};

  for (int i = 3; i < argc; i++)
  {
    strncat(message, argv[i], sizeof(message) - strlen(message) - 1);

    if (i < argc - 1)
      strncat(message, " ", sizeof(message) - strlen(message) - 1);
  }

  char output[MAX_MESSAGE_LENGTH];

  if (mode == 'e')
  {
    caesar_encrypt(message, output, key);
    printf("Encrypted message: %s\n", output);
  }
  else if (mode == 'd')
  {
    caesar_decrypt(message, output, key);
    printf("Decrypted message: %s\n", output);
  }
  else
  {
    fprintf(stderr, "Invalid mode: %s\n", mode);
    return 1;
  }
  
  return 0;
}
#include <stdio.h>

struct stats {
  unsigned long bytes;
  unsigned long lines;
  unsigned long words;
  unsigned long longest;
};

int is_letter(int c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

int count(FILE *f, struct stats *s) {
  unsigned char buf[4096];
  size_t n;
  unsigned long len = 0;
  int last = '\n';

  while ((n = fread(buf, 1, sizeof buf, f)) > 0) {
    for (size_t i = 0; i < n; i++) {
      int c = buf[i];

      if (c == '\n')
        s->lines++;

      if (is_letter(c)) {
        len++;
      } else if (len > 0) {
        s->words++;
        if (len > s->longest)
          s->longest = len;
        len = 0;
      }
      last = c;
    }
    s->bytes += n;
  }

  if (ferror(f))
    return -1;

  if (len > 0) {
    s->words++;
    if (len > s->longest)
      s->longest = len;
  }
  if (s->bytes > 0 && last != '\n')
    s->lines++;

  return 0;
}

void print_stats(const struct stats *s) {
  printf("bajty: %lu\n", s->bytes);
  printf("riadky: %lu\n", s->lines);
  printf("slova: %lu\n", s->words);
  printf("najdlhsie_slovo: %lu\n", s->longest);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Pouzitie: %s SUBOR\n", argv[0]);
    return 2;
  }

  FILE *f = fopen(argv[1], "rb");
  if (f == NULL) {
    fprintf(stderr, "Nemozno otvorit subor %s\n", argv[1]);
    return 1;
  }

  struct stats s = {0, 0, 0, 0};
  int err = count(f, &s);
  fclose(f);

  if (err) {
    fprintf(stderr, "Chyba pri citani suboru %s\n", argv[1]);
    return 1;
  }

  print_stats(&s);
  return 0;
}

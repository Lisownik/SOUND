#ifndef CONFIG_INO
#define CONFIG_INO

struct Configuration{
  int goodRange;
  int mediumRange;
};

Configuration config[] = {
  {60, 80},
  {50, 60},
  {75, 100}
};

size_t configArrLength = 3;

#endif

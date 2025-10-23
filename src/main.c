#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_USRS 10
#define MAX_MINS 10
#define MAX_INTENT 100

int n_usrs = 5;
int n_mins = 4;
int k = 2;
int n_intent = 20;
int usados[MAX_INTENT];
int n_usados = 0;

// "El ataque se llevó a cabo accediendo a t direcciones IP distintas durante t minutos consecutivos"
/* int ips_atacantes[MAX_MINUTES]; */
/* int I[MAX_USERS][MAX_MINUTES]; */

// Ejemplar de prueba
int ips_atc[MAX_MINS] = {11, 22, 33, 44};
int I[MAX_USRS][MAX_MINS] = {
    {11,  0,  0,  0},
    { 0, 22, 33,  0},
    { 0,  0,  0, 44},
    {11, 22,  0, 44},
    { 0,  0, 33, 44}
};

void init()
{
  for (int i = 0; i < n_mins; i++)
  {
    ips_atc[i] = i+1;
    for (int j = 0; j < n_usrs; j++)
    {
      if (rand() % 100 > 60)
      {
        I[j][i] = ips_atc[rand() % n_mins];
      } else {
        I[j][i] = 0;
      }
    }
  }
}

int verificador(int coal[], int n_coal)
{
  for (int min = 0; min < n_mins; min++)
  {
    int accedio = 0;
    for (int i_coal = 0; i_coal < n_coal; i_coal++)
    {
      int usr = coal[i_coal];
      if (I[usr][min] == ips_atc[min])
      {
        accedio = 1;
        break;
      }
    }
    if (accedio == 0)
    {
      return accedio;
    }
  }
  return 1;
}

int adivinanint()
{
  for (int intento = 0; intento < n_intent; intento++)
  {
    int coal[MAX_USRS];
    int mask = rand() % (1 << n_usrs);
    int n_coal = 0;
    int rep = 0;

    do {
      rep = 0;
      for (int i_usd = 0; i_usd < n_usados; i_usd++)
      {
        if (usados[i_usd] == mask)
        {
          rep = 1;
          mask = rand() % (1 << n_usrs);
          break;
        }
      }
    } while (rep);

    usados[n_usados] = mask;
    n_usados++;

    for (int usr = 0; usr < n_usrs; usr++)
    {
      if (mask & (1 << usr))
      {
        coal[n_coal] = usr;
        n_coal++;
      }
    }

    if (n_coal > 1 && n_coal <= k && verificador(coal, n_coal))
    {
      printf("(%d) coal { ", intento + 1);
      for (int i_coal = 0; i_coal < n_coal; i_coal++)
      {
        printf("u%d ", coal[i_coal] + 1);
      }
      printf("}\n");
      return 1;
    }
  }
  return 0;
}

void printinit()
{
  printf("num. de usuarios (%d): ", n_usrs);
  for (int i = 0; i < n_usrs; i++)
  {
    printf("u%d ", i);
  }
  putchar('\n');
  printf("num. mins. (%d) = num. ips (%d)\n", n_mins, n_mins);
  printf("ips atacadas (%d): ", n_mins);
  for (int i = 0; i < n_mins; i++)
  {
    printf("%d   ", ips_atc[i]);
  }
  putchar('\n');
}

int main()
{
  srand(time(NULL));
  printinit();
  if (!adivinanint())
  {
    printf("404: no encontrada en %d intentos (max: %d).\n", n_intent, (1 << n_usrs));
  }
  return 0;
}

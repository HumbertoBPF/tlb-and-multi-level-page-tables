#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "params.h"

typedef struct
{
  int *entries;
  int capacity;
} Tlb;

Tlb *initializeTlb(int capacity)
{
  Tlb *tlb = (Tlb *)malloc(sizeof(Tlb *));
  tlb->capacity = capacity;
  tlb->entries = calloc(capacity, sizeof(int));

  // Initialize all entries as -1, which will indicate the entry is free
  for (int i = 0; i < capacity; i++)
  {
    tlb->entries[i] = -1;
  }

  return tlb;
}

int tlbLookup(int vpn, Tlb *tlb)
{
  int nbBitsVpn = PHYSICAL_ADDRESS_SIZE - PAGE_SIZE;
  int pfnMask = (int)(pow(2, nbBitsVpn) - 1);

  for (int i = 0; i < tlb->capacity; i++)
  {
    int entry = tlb->entries[i];
    int vpnEntry = entry >> nbBitsVpn;

    if (vpnEntry == vpn)
    {
      printf("Cache hit!\n");
      return entry & pfnMask;
    }
  }

  printf("Cache miss!\n");
  return -1;
}

void tlbInsert(int vpn, int pfn, Tlb *tlb)
{
  int nbBitsVpn = PHYSICAL_ADDRESS_SIZE - PAGE_SIZE;
  int entry = (vpn << nbBitsVpn) + pfn;

  for (int i = 0; i < tlb->capacity; i++)
  {
    if (tlb->entries[i] == -1)
    {
      tlb->entries[i] = entry;
      return;
    }
  }

  // If no entry is available, we replace a random one
  // (other strategy like LRU could be used instead, we are going simple here)
  int randomIndex = rand() % (tlb->capacity);
  tlb->entries[randomIndex] = entry;
}
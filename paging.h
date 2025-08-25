#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "params.h"
#include "tlb.h"

typedef struct
{
  int entry;
  bool valid;
} PageTableEntry;

typedef struct
{
  PageTableEntry *entries;
  int capacity;
} PageTable;

typedef struct
{
  void *addr;
  bool valid;
} PageDirectoryEntry;

typedef struct
{
  PageDirectoryEntry *entries;
  int capacity;
} PageDirectory;

PageDirectory *initializePageDirectory()
{
  PageDirectory *pageDirectory = malloc(sizeof(PageDirectory *));

  int vpnSize = ADDRESS_SPACE_SIZE - PAGE_SIZE;
  int pageDirectorySize = vpnSize - PAGE_TABLE_INDEX_SIZE;

  int capacity = (int)pow(2, pageDirectorySize);

  pageDirectory->capacity = capacity;
  pageDirectory->entries = calloc(capacity, sizeof(PageDirectoryEntry));

  return pageDirectory;
}

PageTable *initializePageTable()
{
  PageTable *pageTable = malloc(sizeof(PageTable *));
  int capacity = (int)pow(2, PAGE_TABLE_INDEX_SIZE);

  pageTable->capacity = capacity;
  pageTable->entries = calloc(capacity, sizeof(PageTableEntry *));

  for (int i = 0; i < capacity; i++)
  {
    PageTableEntry pte;

    pte.entry = -1;
    pte.valid = false;

    pageTable->entries[i] = pte;
  }

  return pageTable;
}

int translateAddress(int virtualAddr, PageDirectory *pageDirectory, Tlb *tlb)
{
  int vpnMask = ((int)pow(2, ADDRESS_SPACE_SIZE) - 1) ^ ((int)pow(2, PAGE_SIZE) - 1);
  int offsetMask = ((int)pow(2, PAGE_SIZE) - 1);

  int vpn = (virtualAddr & vpnMask) >> PAGE_SIZE;
  int offset = virtualAddr & offsetMask;

  int pfn = tlbLookup(vpn, tlb);

  // If no entry is found in the TLB (cache miss), go to the SOT
  if (pfn == -1)
  {
    int pageDirectoryIndexMask = ((int)pow(2, ADDRESS_SPACE_SIZE) - 1) ^ ((int)pow(2, PAGE_TABLE_INDEX_SIZE + PAGE_SIZE) - 1);
    int pageTableIndexMask = ((int)pow(2, PAGE_TABLE_INDEX_SIZE + PAGE_SIZE) - 1) ^ ((int)pow(2, PAGE_SIZE) - 1);

    // Extract the Page Directory Index, the Page Table Index, and the offset from the virtual address
    int pageDirectoryIndex = (virtualAddr & pageDirectoryIndexMask) >> (PAGE_SIZE + PAGE_TABLE_INDEX_SIZE);
    int pageTableIndex = (virtualAddr & pageTableIndexMask) >> PAGE_SIZE;

    // Locate the page within the Page Directory
    PageDirectoryEntry pde = pageDirectory->entries[pageDirectoryIndex];

    // Invalid Page Directory Entry
    if (!pde.valid)
    {
      return -1;
    }

    // Locate the entry within the Page Table
    PageTable *pageTable = (PageTable *)pde.addr;
    PageTableEntry pte = pageTable->entries[pageTableIndex];

    // Invalid Page Table Entry
    if (!pte.valid)
    {
      return -1;
    }

    // Fetch the PTE and obtain the PFN
    tlbInsert(vpn, pte.entry, tlb);
    return translateAddress(virtualAddr, pageDirectory, tlb);
  }

  // Compute the physical address by incorporating the offset to the PFN
  int physAddr = (pfn << PAGE_SIZE) | offset;

  return physAddr;
}
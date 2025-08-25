#include "paging.h"

int main()
{
  Tlb *tlb = initializeTlb(10);
  PageDirectory *pageDirectory = initializePageDirectory();

  PageTable *pageTable0 = initializePageTable();

  pageTable0->entries[0].entry = 12;
  pageTable0->entries[0].valid = true;

  pageTable0->entries[1].entry = 13;
  pageTable0->entries[1].valid = true;

  pageTable0->entries[3].entry = 100;
  pageTable0->entries[3].valid = true;

  pageDirectory->entries[0].addr = pageTable0;
  pageDirectory->entries[0].valid = true;

  PageTable *pageTable3 = initializePageTable();

  pageTable3->entries[2].entry = 86;
  pageTable3->entries[2].valid = true;

  pageTable3->entries[3].entry = 15;
  pageTable3->entries[3].valid = true;

  pageDirectory->entries[3].addr = pageTable3;
  pageDirectory->entries[3].valid = true;

  int physicalAddr = translateAddress(21, pageDirectory, tlb);
  printf("Translated address = %d\n", physicalAddr);

  physicalAddr = translateAddress(21, pageDirectory, tlb);
  printf("Translated address = %d\n", physicalAddr);

  return 0;
}
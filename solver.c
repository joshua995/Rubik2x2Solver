#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

#define MAX_SIZE 3674160

#define U_MOVE 0
#define Ui_MOVE 1
#define U2_MOVE 2
#define D_MOVE 3
#define Di_MOVE 4
#define D2_MOVE 5
#define R_MOVE 6
#define Ri_MOVE 7
#define R2_MOVE 8
#define L_MOVE 9
#define Li_MOVE 10
#define L2_MOVE 11
#define F_MOVE 12
#define Fi_MOVE 13
#define F2_MOVE 14
#define B_MOVE 15
#define Bi_MOVE 16
#define B2_MOVE 17
#define X_MOVE 18
#define Xi_MOVE 19
#define X2_MOVE 20
#define Z_MOVE 21
#define Zi_MOVE 22
#define Z2_MOVE 23
#define Y_MOVE 24
#define Yi_MOVE 25
#define Y2_MOVE 26

#define WHITE 0b000
#define YELLOW 0b001
#define BLUE 0b010
#define GREEN 0b011
#define RED 0b100
#define ORANGE 0b101

#define ULB 0b000
#define UBR 0b001
#define URF 0b010
#define UFL 0b011
#define DLF 0b100
#define DFR 0b101
#define DRB 0b110
#define DBL 0b111

#define PERM_OFFSET 16
#define ULB_OFFSET 21 + PERM_OFFSET
#define UBR_OFFSET 18 + PERM_OFFSET
#define URF_OFFSET 15 + PERM_OFFSET
#define UFL_OFFSET 12 + PERM_OFFSET
#define DLF_OFFSET 9 + PERM_OFFSET
#define DFR_OFFSET 6 + PERM_OFFSET
#define DRB_OFFSET 3 + PERM_OFFSET
#define DBL_OFFSET 0 + PERM_OFFSET

#define ULB_OFFSET_O 14 // * 2
#define UBR_OFFSET_O 12
#define URF_OFFSET_O 10
#define UFL_OFFSET_O 8
#define DLF_OFFSET_O 6
#define DFR_OFFSET_O 4
#define DRB_OFFSET_O 2
#define DBL_OFFSET_O 0

static const uint8_t CORNER_COLORS[8][3] = {
    {YELLOW, BLUE, ORANGE}, {YELLOW, ORANGE, GREEN}, {YELLOW, GREEN, RED},   {YELLOW, RED, BLUE},
    {WHITE, BLUE, RED},     {WHITE, RED, GREEN},     {WHITE, GREEN, ORANGE}, {WHITE, ORANGE, BLUE},
};

typedef struct StateStruct {
  uint64_t cube;
  uint64_t movesNdepth;
  uint32_t canonMoves;
} State;

static State states[MAX_SIZE];
static uint32_t stateI = 0;

static uint64_t cube = 0b0000010100111001011101110000000000000000;

void displayCube() {
  // Extract corner colors
  uint8_t ULBcorner = (cube >> ULB_OFFSET) & 0b111;
  uint8_t ULBcornerO = (cube >> ULB_OFFSET_O) & 0b11;
  uint8_t ULBcolorU = CORNER_COLORS[ULBcorner][ULBcornerO];
  uint8_t ULBcolorL = CORNER_COLORS[ULBcorner][(ULBcornerO + 1) % 3];
  uint8_t ULBcolorB = CORNER_COLORS[ULBcorner][(ULBcornerO + 2) % 3];
  printf("%d %d %d\n", ULBcolorU, ULBcolorL, ULBcolorB);
}

int main() {
  //   FILE *file = fopen("lookupFile.txt", "r");

  //   if (file == NULL) {
  //     perror("Error opening file");
  //     return 1;
  //   }

  //   uint64_t cube, movesNDepth;
  //   int canonMoves;

  //   while (fscanf(file, "%" SCNu64 " %" SCNu64 " %d", &cube, &movesNDepth, &canonMoves) == 3) {
  //     State s = {cube, movesNDepth, canonMoves};
  //     states[stateI++] = s;
  //   }

  //   fclose(file);

  //   for (int i = 0; i < MAX_SIZE; i++) {
  //     printf("%" PRId64 "\n", states[i].cube);
  //   }

  displayCube();
  return 0;
}
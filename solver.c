#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

#define MAX_SIZE 3674166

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

#define ULB 0b000ul
#define UBR 0b001ul
#define URF 0b010ul
#define UFL 0b011ul
#define DLF 0b100ul
#define DFR 0b101ul
#define DRB 0b110ul
#define DBL 0b111ul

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

#define ORIENT0 0b00
#define ORIENT1 0b01 // i.e. ULB -> BUL
#define ORIENT2 0b10 // i.e. ULB -> LBU

#define EXTRACT_CORNER(name, offset, offsetO, face1, face2, face3)                                                     \
  uint8_t name##corner = (cube >> offset) & 0b111;                                                                     \
  uint8_t name##cornerO = (cube >> offsetO) & 0b11;                                                                    \
  uint8_t name##color##face1 = CORNER_COLORS[name##corner][name##cornerO];                                             \
  uint8_t name##color##face2 = CORNER_COLORS[name##corner][(name##cornerO + 2) % 3];                                   \
  uint8_t name##color##face3 = CORNER_COLORS[name##corner][(name##cornerO + 1) % 3]

static const uint8_t CORNER_COLORS[8][3] = {
    {YELLOW, ORANGE, BLUE}, {YELLOW, GREEN, ORANGE}, {YELLOW, RED, GREEN},   {YELLOW, BLUE, RED},
    {WHITE, RED, BLUE},     {WHITE, GREEN, RED},     {WHITE, ORANGE, GREEN}, {WHITE, BLUE, ORANGE},
};

typedef struct StateStruct {
  uint64_t cube;
  uint64_t movesNdepth;
  uint32_t canonMoves;
} State;

static State states[MAX_SIZE];
static uint32_t stateI = 0;

static uint64_t cube = 0ul;

static char userInputCube[24];
static int currentInputIndex = 0;

char *getColor(uint8_t sticker) {
  switch (sticker) {
  case WHITE:
    return "\x1B[37mW";
  case YELLOW:
    return "\x1B[33mY";
  case BLUE:
    return "\x1B[34mB";
  case GREEN:
    return "\x1B[32mG";
  case RED:
    return "\x1B[31mR";
  default:
    return "\x1B[38;2;255;125;0mO";
  }
}

void displayCube() {
  // Extract corner colors
  EXTRACT_CORNER(ULB, ULB_OFFSET, ULB_OFFSET_O, U, L, B);
  EXTRACT_CORNER(UBR, UBR_OFFSET, UBR_OFFSET_O, U, B, R);
  EXTRACT_CORNER(URF, URF_OFFSET, URF_OFFSET_O, U, R, F);
  EXTRACT_CORNER(UFL, UFL_OFFSET, UFL_OFFSET_O, U, F, L);

  EXTRACT_CORNER(DLF, DLF_OFFSET, DLF_OFFSET_O, D, L, F);
  EXTRACT_CORNER(DFR, DFR_OFFSET, DFR_OFFSET_O, D, F, R);
  EXTRACT_CORNER(DRB, DRB_OFFSET, DRB_OFFSET_O, D, R, B);
  EXTRACT_CORNER(DBL, DBL_OFFSET, DBL_OFFSET_O, D, B, L);

  printf("  %s%s\n", getColor(ULBcolorU), getColor(UBRcolorU));
  printf("  %s%s\n", getColor(UFLcolorU), getColor(URFcolorU));
  printf("%s%s%s%s%s%s%s%s\n", getColor(ULBcolorL), getColor(UFLcolorL), getColor(UFLcolorF), getColor(URFcolorF),
         getColor(URFcolorR), getColor(UBRcolorR), getColor(UBRcolorB), getColor(ULBcolorB));
  printf("%s%s%s%s%s%s%s%s\n", getColor(DBLcolorL), getColor(DLFcolorL), getColor(DLFcolorF), getColor(DFRcolorF),
         getColor(DFRcolorR), getColor(DRBcolorR), getColor(DRBcolorB), getColor(DBLcolorB));
  printf("  %s%s\n", getColor(DLFcolorD), getColor(DFRcolorD));
  printf("  %s%s\n", getColor(DBLcolorD), getColor(DRBcolorD));
}

char *getMoves(uint8_t moveBits) {
  switch (moveBits) {
  case U_MOVE:
    return "U";
  case Ui_MOVE:
    return "U'";
  case U2_MOVE:
    return "U2";
  case D_MOVE:
    return "D";
  case Di_MOVE:
    return "D'";
  case D2_MOVE:
    return "D2";
  case R_MOVE:
    return "R";
  case Ri_MOVE:
    return "R'";
  case R2_MOVE:
    return "R2";
  case L_MOVE:
    return "L";
  case Li_MOVE:
    return "L'";
  case L2_MOVE:
    return "L2";
  case F_MOVE:
    return "F";
  case Fi_MOVE:
    return "F'";
  case F2_MOVE:
    return "F2";
  case B_MOVE:
    return "B";
  case Bi_MOVE:
    return "B'";
  case B2_MOVE:
    return "B2";
  case X_MOVE:
    return "x";
  case Xi_MOVE:
    return "x'";
  case X2_MOVE:
    return "x2";
  case Z_MOVE:
    return "z";
  case Zi_MOVE:
    return "z'";
  case Z2_MOVE:
    return "z2";
  case Y_MOVE:
    return "y";
  case Yi_MOVE:
    return "y'";
  default: // Y2_MOVE
    return "y2";
  }
}

char *getOppositeMoves(uint8_t moveBits) {
  switch (moveBits) {
  case U_MOVE:
    return "U'";
  case Ui_MOVE:
    return "U";
  case U2_MOVE:
    return "U2";
  case D_MOVE:
    return "D'";
  case Di_MOVE:
    return "D";
  case D2_MOVE:
    return "D2";
  case R_MOVE:
    return "R'";
  case Ri_MOVE:
    return "R";
  case R2_MOVE:
    return "R2";
  case L_MOVE:
    return "L'";
  case Li_MOVE:
    return "L";
  case L2_MOVE:
    return "L2";
  case F_MOVE:
    return "F'";
  case Fi_MOVE:
    return "F";
  case F2_MOVE:
    return "F2";
  case B_MOVE:
    return "B'";
  case Bi_MOVE:
    return "B";
  case B2_MOVE:
    return "B2";
  case X_MOVE:
    return "x'";
  case Xi_MOVE:
    return "x";
  case X2_MOVE:
    return "x2";
  case Z_MOVE:
    return "z'";
  case Zi_MOVE:
    return "z";
  case Z2_MOVE:
    return "z2";
  case Y_MOVE:
    return "y'";
  case Yi_MOVE:
    return "y";
  default: // Y2_MOVE
    return "y2";
  }
}

void displayMovesToSolve(uint64_t inputCube) {
  for (int i = 0; i < MAX_SIZE; i++) {
    if (states[i].cube == inputCube) {
      printf("%" PRId64 " %d\n", states[i].movesNdepth, states[i].canonMoves);
      // printf("%s", getMoves(states[i].canonMoves & 0b11111));
      printf("%s", getOppositeMoves(states[i].canonMoves & 0b11111));
      // Two canonicalization moves
      if (states[i].canonMoves > 26) {
        // printf(" %s\n", getMoves((states[i].canonMoves >> 5) & 0b11111));
        printf(" %s\n", getOppositeMoves((states[i].canonMoves >> 5) & 0b11111));
      }
      printf("\n");
      uint8_t depth = states[i].movesNdepth & 0b1111;
      uint64_t moves = states[i].movesNdepth >> 4;
      for (int m; m < depth; m++) {
        // printf(" %s\n", getMoves(moves & 0b11111));
        printf(" %s\n", getOppositeMoves(moves & 0b11111));
        moves = moves >> 5;
      }
      break;
    }
  }
}

void displayInputCube() {
  userInputCube[currentInputIndex] = '_';
  printf("  %c%c\n", userInputCube[0], userInputCube[1]);
  printf("  %c%c\n", userInputCube[2], userInputCube[3]);
  printf("%c%c%c%c%c%c%c%c\n", userInputCube[4], userInputCube[5], userInputCube[8], userInputCube[9],
         userInputCube[12], userInputCube[13], userInputCube[16], userInputCube[17]);
  printf("%c%c%c%c%c%c%c%c\n", userInputCube[6], userInputCube[7], userInputCube[10], userInputCube[11],
         userInputCube[14], userInputCube[15], userInputCube[18], userInputCube[19]);
  printf("  %c%c\n", userInputCube[20], userInputCube[21]);
  printf("  %c%c\n", userInputCube[22], userInputCube[23]);
}

void getUserInput() {
  while (currentInputIndex < 24) {
    char input;

    printf("\nEnter a character: ");
    if (scanf(" %c", &input) != 1) {
      fprintf(stderr, "Input Error");
    }

    userInputCube[currentInputIndex++] = input - 32;
    displayInputCube();
  }
}

void convertInputCube() {
  // ULB Corner indices 0,4,17
  if (userInputCube[0] == 'Y' && userInputCube[4] == 'B' && userInputCube[17] == 'O') {
    cube = cube | (ULB << ULB_OFFSET) | ORIENT0 << ULB_OFFSET_O;
  } else if (userInputCube[0] == 'O' && userInputCube[4] == 'Y' && userInputCube[17] == 'B') {
    cube = cube | (ULB << ULB_OFFSET) | ORIENT1 << ULB_OFFSET_O;
  } else if (userInputCube[0] == 'B' && userInputCube[4] == 'O' && userInputCube[17] == 'Y') {
    cube = cube | (ULB << ULB_OFFSET) | ORIENT2 << ULB_OFFSET_O;
  }
}

int main() {
  displayInputCube();
  getUserInput();
  convertInputCube();

  FILE *file = fopen("lookupFile.txt", "r");

  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  uint64_t cubeI, movesNDepth;
  uint32_t canonMoves;

  while (fscanf(file, "%" SCNu64 " %" SCNu64 " %" SCNu32, &cubeI, &movesNDepth, &canonMoves) == 3) {
    State s = {cubeI, movesNDepth, canonMoves};
    states[stateI++] = s;
  }

  fclose(file);

  displayCube();

  cube = 973825927334;
  displayMovesToSolve(cube);
  displayCube();

  struct timespec startT;
  clock_gettime(CLOCK_MONOTONIC, &startT);

  return 0;
}
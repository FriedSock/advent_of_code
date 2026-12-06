// SPDX-License-Identifier: MIT AND LicenseRef-NoAiLicense-Addendum
// SPDX-FileCopyrightText: 2026 Jack Bracewell
//
// This file is licensed under the MIT License with the NoAiLicense Addendum.
// You may use, modify, and distribute this file under the MIT License terms,
// EXCEPT that this file may NOT be used to train, fine-tune, validate, or
// otherwise improve any machine learning, generative AI, large language model
// (LLM), or similar technology, whether existing or yet to be invented.
// See LICENSE for full terms

#include <stdio.h>
#include <stdlib.h>

#define TREE_CHAR '#'
#define OUT_OF_BOUNDS_CHAR 'O'

// would be nice to just read it all in one go
void getFileRowsAndCols(FILE* file, int* rows, int* cols) {
    int current_line_length = 0;
    int ch;

    do
    {
      ch = fgetc(file);
      current_line_length += 1;
      if (ch == '\n') {
        (*rows)++;
        if (*cols < current_line_length) {
          *cols = current_line_length;
        }
        current_line_length = 0;
      }
    } while (ch != EOF);

    // we dont care about the newline
    (*cols)--;
    rewind(file);
}

void populateGrid(FILE* file, char* grid, int rows, int cols) {
  int i, j;
  char ch;

  for (i = 0; i < rows; i++) {
    for(j = 0; j < cols + 1; j++) {
      ch = fgetc(file);
      if (ch == 35) {
        grid[i * cols + j] = '#';
      } else if (ch == '.') {
        grid[i * cols + j] = '.';
      }
    }
  }
}

void printGrid(char* grid, int rows, int cols) {
  int i, j;
  for(i = 0; i < rows; i++) {
    for(j = 0; j < cols; j++) {
      printf("%c", grid[i * cols + j]);
    }
    printf("\n");
  }
}

char gridValueAt(char* grid, int rows, int cols, int row, int col) {
  if(col >= cols || row >= rows || row < 0 || col < 0)
    return OUT_OF_BOUNDS_CHAR;

  return grid[row * cols + col];
}

#define ROTATE_AND_CONTINUE\
        topRightRow += 1;\
        topRightCol -=1;\
        bottomRightCol -= 2;\
        bottomLeftRow -=1;\
        bottomLeftCol -= 1;\
        continue;

int squaresFor(char* grid, int rows, int cols, int row, int col) {
  if(gridValueAt(grid, rows, cols, row, col) != TREE_CHAR) {
    return 0;
  }

  int squareCount = 0;
  int size = 0;

  while(1) {
    size++;

    int topRightRow = row;
    int topRightCol = col + size;
    int bottomRightRow = row + size;
    int bottomRightCol = col + size;
    int bottomLeftRow = row + size;
    int bottomLeftCol = col;

    // The square is wider than the grid - there must be an
    // easier way of short circuiting
    if(size == cols)
      return squareCount;

    int i;
    for(i = 0; i < size; i++) {
      if(gridValueAt(grid, rows, cols, bottomRightRow, bottomRightCol) != TREE_CHAR) {
        ROTATE_AND_CONTINUE
      }

      if(gridValueAt(grid, rows, cols, topRightRow, topRightCol) != TREE_CHAR) {
        ROTATE_AND_CONTINUE
      }

      if(gridValueAt(grid, rows, cols, bottomLeftRow, bottomLeftCol) != TREE_CHAR) {
        ROTATE_AND_CONTINUE
      }

      squareCount++;
      ROTATE_AND_CONTINUE
    }
  }
}



int main() {
  int rows = 0, cols = 0;
  FILE *file = fopen("input.txt", "r");
  getFileRowsAndCols(file, &rows, &cols);

  char *grid = malloc(rows * cols);
  populateGrid(file, grid, rows, cols);

  int acc = 0, i = 0, j = 0;
  for (i = 0; i < rows; i++) {
    for(j = 0; j < cols; j++) {
      acc += squaresFor(grid, rows, cols, i, j);
    }
  }
  printf("total: %i\n", acc);

  return 0;
}

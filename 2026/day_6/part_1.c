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
#include <stdbool.h>
#include <math.h>

int read_number(FILE* file, char* terminating_char) {
  int ch;
  int digit = 0;

  while(1) {
    ch = fgetc(file);
    if (ch > 47 && ch < 58) {
      digit *= 10;
      digit += ch - 48;
    } else {
      *terminating_char = ch;
      return digit;
    }
  };

  return digit;
}

void add_neighbour(int nodes[][4], int current_node, int neighbour, bool* current_node_was_empty) {
  int address = 0;
  *current_node_was_empty = false;

  while (1) {
    if (nodes[current_node][address] == neighbour)
      return;
    if (nodes[current_node][address] != 0) {
      address++;
      continue;
    }
    nodes[current_node][address] = neighbour;
    if(address == 0)
      *current_node_was_empty = true;

    return;
  };
}

void load_nodes(char* filename, int nodes[][4], int* total_nodes) {
  FILE *file = fopen(filename, "r");

  char terminating_char = 0;

  while(1) {
    int current_number = read_number(file, &terminating_char);
    if(terminating_char == EOF)
      break;

    do
    {
      int neighbour = read_number(file, &terminating_char);
      bool new_node_added = false;
      add_neighbour(nodes, current_number, neighbour, &new_node_added);
      if(new_node_added)
        (*total_nodes)++;
      add_neighbour(nodes, neighbour, current_number, &new_node_added);
      if(new_node_added)
        (*total_nodes)++;
    } while (terminating_char != '\n');
  };

  /*
  for(int i=1; i < 2027; i++) {
    printf("node %i: ", i);
    for(int j=0; j < 4; j++) {
      int n = nodes[i][j];
      printf(" %i", n);
    }
    printf("\n");
  }
  */
}

int find_corner(int nodes[][4]) {
  int address = 0;
  while(1) {
    if(nodes[address][0] != 0 && nodes[address][2] == 0)
      return address;
    address++;
  }
}

int find_center(int nodes[][4], int current_node, int steps_to_center, int exclude_neighbour1, int exclude_neighbour2) {
  // find 2 non-excluded nodes
  int non_excluded_neighbours[2] = {0};
  int non_excluded_neighbours_index = 0;

  for(int i=0; i<4; i++) {
    int candidate = nodes[current_node][i];
    if (candidate != exclude_neighbour1 && candidate != exclude_neighbour2) {
      non_excluded_neighbours[non_excluded_neighbours_index] = candidate;
      if(non_excluded_neighbours_index == 1) {
        break;
      } else {
        non_excluded_neighbours_index++;
      }
    }
  }

  // find the shared neighbour
  int shared_neighbour = 0;
  for(int i=0; i<4; i++) {
    int candidate = nodes[non_excluded_neighbours[0]][i];
    if(candidate == current_node)
      continue;

    for(int j=0; j<4; j++) {
      if(candidate == nodes[non_excluded_neighbours[1]][j]) {
        shared_neighbour = candidate;
        break;
      }
    }
    if(shared_neighbour != 0)
      break;
  }

  if(steps_to_center == 1)
    return shared_neighbour;

  return find_center(
    nodes,
    shared_neighbour,
    steps_to_center-1,
    non_excluded_neighbours[0],
    non_excluded_neighbours[1]
  );
}

int main() {
  int nodes[2027][4] = {0};
  int total_nodes = 0;

  load_nodes("input.txt", nodes, &total_nodes);
  int square_width = (int)sqrt(total_nodes);
  int steps_required_to_center = square_width / 2;

  int corner = find_corner(nodes);

  int center = find_center(nodes, corner, steps_required_to_center, 0, 0);
  printf("center %i\n", center);

  return 0;
}

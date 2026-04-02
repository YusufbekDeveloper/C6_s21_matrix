#include <stdlib.h>

#include "../s21_matrix.h"
int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0 || result == NULL) return INCORRECT;

  int error_code = OK;
  result->rows = rows;
  result->columns = columns;
  result->matrix = malloc(rows * sizeof(double *));

  if (result->matrix != NULL) {
    for (int i = 0; error_code == 0 && i < rows; i++) {
      result->matrix[i] = calloc(columns, sizeof(double));

      if (result->matrix[i] == NULL) {
        s21_remove_matrix(result);
        error_code = INCORRECT;
      }
    }

  } else
    error_code = INCORRECT;

  return error_code;
}
#include "../s21_matrix.h"

int s21_inverse_matrix(matrix_t* A, matrix_t* result) {
  int exit_status = OK;
  if (A != NULL && result != NULL && A->rows > 0 && A->columns > 0) {
    double det = 0;
    if (A->rows == A->columns && s21_determinant(A, &det) == OK && det != 0) {
      matrix_t components;
      exit_status = s21_calc_complements(A, &components);
      if (exit_status == OK) {
        matrix_t transposed_components;
        exit_status = s21_transpose(&components, &transposed_components);
        s21_remove_matrix(&components);
        if (exit_status == OK) {
          s21_mult_number(&transposed_components, (1 / det), result);
          s21_remove_matrix(&transposed_components);
        }
      }

    } else
      exit_status = CALC_ERROR;
  } else
    exit_status = INCORRECT;

  return exit_status;
}
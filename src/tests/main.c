#include "tests.h"

int main(void) {
  Suite* list[] = {game_suite(),

                   NULL};

  for (int i = 0; list[i] != NULL; i++) {
    SRunner* sr = srunner_create(list[i]);
    srunner_run_all(sr, CK_NORMAL);
    srunner_free(sr);
  }

  return 0;
}

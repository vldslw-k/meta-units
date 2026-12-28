#include <metaunits/metaunits.h>
#include <stdio.h>

/* A string saved by an earlier build of the application. */
static void restore(const char* saved) {
  const mu_unit* unit = mu_find_unit(saved);
  if (unit) {
    printf("find %s %u\n", saved, (unsigned)unit->type);
  } else {
    printf("find %s none\n", saved);
  }
}

int main(void) {
  restore("C");
  restore("MPa");
  const mu_unit_span units = mu_get_units();
  for (size_t i = 0; i < units.size; ++i) {
    const mu_unit* unit = &units.data[i];
    const mu_unit_type first = mu_get_compatible_units(unit->quantity).data[0].type;
    printf("%u %s %d %.17g\n", (unsigned)unit->type, unit->symbol, (int)mu_is_compatible(unit->type, first),
           mu_convert(unit->type, first, 1.0));
  }
  return 0;
}

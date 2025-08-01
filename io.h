#ifndef IO_H
#define IO_H

#include "garage.h"

void load_events(Garage *g, const char *filename);
void generate_report(const Garage *g, const char *filename);

#endif
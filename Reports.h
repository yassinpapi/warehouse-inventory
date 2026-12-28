#ifndef REPORTS_H
#define REPORTS_H
#include <vector>
#include "Types.h"

void categoryReport(ostream& out, const vector<Item>& v);
void lowStockReport(ostream& out, const vector<Item>& v, int limit = 5);
#endif

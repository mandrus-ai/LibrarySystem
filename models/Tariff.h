#ifndef TARIFF_H
#define TARIFF_H

#include <QString>

class Tariff
{
public:
    Tariff();

    int idTariff;
    QString tariffName;
    QString valueCategory;
    double depositAmount;
    double minCost;
    double costPerDay;
};

#endif // TARIFF_H

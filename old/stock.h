//
// Created by katar on 28.03.2024.
//

#ifndef STOCK_H
#define STOCK_H
#include <string>


class stock {
public:
    std::string date;
    double open;
    double high;
    double low;
    double close;
    double volume;

    stock(std::string date, double open, double high, double low, double close, double volume);

    ~stock();
};



#endif //STOCK_H

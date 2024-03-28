//
// Created by katar on 28.03.2024.
//

#include "stock.h"

// new instance of stock
stock::stock(std::string date, double open, double high, double low, double close, double volume) :
date(date), open(open), high(high), low(low), close(close), volume(volume){}

stock::~stock() {
}


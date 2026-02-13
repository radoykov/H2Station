#pragma once/*
#include <memory>
#include "classes/station/station.h"

std::unique_ptr<software::Station> createStation();

/**
 *@brief Function that create classes
* @tparam T Type of software configuration
* @tparam U Type of hardware configuration
* @tparam V Type for software class created
* @tparam W Type for hardware class
* @param jsonKey Key that referes to data
* @param path
* @return returns vector containing records of given class type
*//*
template<typename T, typename U, typename V, typename W>
std::vector<std::unique_ptr<V>> helperFunc(std::string jsonKey, const char *path) ;
*/
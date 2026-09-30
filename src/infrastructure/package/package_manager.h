#pragma once

#include <vector>

#include "model/driver.h"


namespace lpm {


class PackageManager
{

public:


    std::vector<Driver>
    get_installed_drivers();



};


}
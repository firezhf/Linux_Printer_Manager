#pragma once


#include "infrastructure/package/package_manager.h"


namespace lpm {


class DriverManager
{

private:

    PackageManager package_manager_;


public:


std::vector<Driver>
list_drivers()
{

    return package_manager_
        .get_installed_drivers();

}


};


}
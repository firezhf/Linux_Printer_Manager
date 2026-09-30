#include "infrastructure/package/package_manager.h"

#include <cstdio>



namespace lpm {


std::vector<Driver>
PackageManager::get_installed_drivers()
{

    std::vector<Driver> result;


    FILE* fp =
        popen(
        "dpkg -l | grep -Ei 'cups|canon|printer|ufr|gutenprint'",
        "r");



    if(!fp)
        return result;



    char buffer[512];


    while(
        fgets(buffer,sizeof(buffer),fp))
    {

        Driver d;


        d.package =
            buffer;


        d.name =
            "Printer Driver";


        d.version =
            "unknown";


        result.push_back(d);

    }



    pclose(fp);



    return result;

}


}
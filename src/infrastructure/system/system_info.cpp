#include "infrastructure/system/system_info.h"

#include <sys/utsname.h>

#include <fstream>

#include <gtk/gtk.h>

#include <cups/cups.h>



namespace lpm {

EnvironmentInfo SystemInfo::get() const
{

    EnvironmentInfo info;


    /*
     * Linux Distribution
     */

    std::ifstream file(
        "/etc/os-release");


    std::string line;


    while(std::getline(file,line))
    {

        if(line.find("PRETTY_NAME=")==0)
        {

            info.distribution =
                line.substr(13);


            info.distribution.erase(
                0,
                info.distribution.find_first_not_of("\""));


            info.distribution.erase(
                info.distribution.find_last_not_of("\"")+1);


        }

    }



    /*
     * Kernel
     */


    struct utsname u{};


    if(uname(&u)==0)
    {

        info.kernel =
            u.release;


        info.architecture =
            u.machine;

    }



    /*
     * GTK
     */

    info.gtk_version =
        std::to_string(
            gtk_get_major_version())
        +
        "."
        +
        std::to_string(
            gtk_get_minor_version())
        +
        "."
        +
        std::to_string(
            gtk_get_micro_version());



    /*
     * CUPS
     */

    info.cups_version =
        std::to_string(
            CUPS_VERSION_MAJOR)
        +
        "."
        +
        std::to_string(
            CUPS_VERSION_MINOR);



    return info;

}


}
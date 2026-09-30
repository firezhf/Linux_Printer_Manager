#pragma once
#include <string>
namespace lpm
{
    struct EnvironmentInfo 
    {
        std::string distribution;
        std::string version;
        std::string architecture;
        std::string kernel;
        std::string gtk_version;
        std::string cups_version;
    }; 
}

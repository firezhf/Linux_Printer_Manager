#pragma once

#include "infrastructure/system/system_info.h"


namespace lpm {
    class EnvironmentManager
    {
        private:
            SystemInfo system_info_;
        
        public:
            EnvironmentInfo get_environment()
            {
                return system_info_.get();
            }
    };
    
}
#include "infrastructure/cups/cups_client.h"
#include <cups/cups.h>
namespace lpm {
std::vector<Printer> CupsClient::get_printers() const
{
    std::vector<Printer> printers;

    cups_dest_t *dests = nullptr;

    int count = cupsGetDests(&dests);

    if (count > 0 && dests)
    {
        for (int i = 0; i < count; i++)
        {
            Printer printer;

            printer.name =
                dests[i].name ?
                dests[i].name :
                "";

            printer.is_default =
                dests[i].is_default;


            auto *uri =
                cupsGetOption(
                    "device-uri",
                    dests[i].num_options,
                    dests[i].options);


            auto *info =
                cupsGetOption(
                    "printer-info",
                    dests[i].num_options,
                    dests[i].options);


            printer.device_uri =
                uri ? uri : "";


            printer.make_model =
                info ? info : "";


            printer.state =
                "unknown";


            printers.push_back(printer);
        }


        cupsFreeDests(count, dests);
    }


    return printers;
}

bool CupsClient::set_default_printer(
    const std::string& name) const
{
    cupsSetDefaultDest(
        name.c_str(),
        nullptr,
        0,
        nullptr
    );

    return true;
}

}

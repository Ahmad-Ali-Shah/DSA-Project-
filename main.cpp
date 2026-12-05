#include "Headers/core/allocationTracker.h"
#include "Headers/engine/runner.h"

int main(int argc, char *argv[])
{

    {

        Runner runner;

        if (argc > 1)
        {

            runner.dispatchLine("run " + string(argv[1]));

        }
        else
        {

            runner.run();

        }

    }

    if (!printGlobalAllocationReportAndCheckLeaks())
    {

        return 1;

    }

    return 0;

}

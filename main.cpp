#include "Headers/core/allocationTracker.h"
#include "Headers/engine/runner.h"

int main(int argumentCount, char *argumentValues[])
{

    {

        Runner runner;

        if (argumentCount > 1)
        {

            runner.dispatchLine("run " + string(argumentValues[1]));

        }
        else
        {

            runner.run();

        }

    }

    if (!AllocationTracker::printReportAndCheckLeaks())
    {

        return 1;

    }

    return 0;

}

/*
* ============================================================================
*  Name     : Journey2Functions.cpp
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#include "Journey2Functions.h"

const void NJourney2Functions::AppendFullPath(const TDesC& aFilename, TFileName& aFullName)
{
    TFileName appNamePath;

    // Get the full name and path of the application
    appNamePath = CEikonEnv::Static()->EikAppUi()->Application()->AppFullName();
    // Gets the drive letter and path from a file name. 
    aFullName = BaflUtils::DriveAndPathFromFullName(appNamePath);

    #if defined(__WINS__) // if the resources are in emulators c (not z)
    aFullName.Replace(0,1,_L("c"));
    #endif

    // Combine the path and the filename from the parameter
    aFullName.Append(aFilename);
}

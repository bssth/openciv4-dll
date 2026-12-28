#pragma once

#ifndef CV_LOAD_CHECK_H
#define CV_LOAD_CHECK_H

// openciv4: what a saved game says is checked while it is read. A save may come from another computer (a multiplayer
// host sends one to whoever joins), and its counts, places and types are used as sizes and indexes. A value the game
// could not have written stops the load with an error, which the engine reports like any save it cannot read.
// The save's layout is untouched: every check is on a value after it is read.

#include <stdexcept>
#include <string>

#include "FDataStreamBase.h"

inline void loadCheck(bool bRight, const char* szWhat)
{
	if (!bRight)
	{
		throw std::runtime_error(std::string("the saved game is damaged: ") + szWhat);
	}
}

// One of iNum types, or none (-1).
inline void loadCheckType(int iValue, int iNum, const char* szWhat)
{
	loadCheck((iValue >= -1) && (iValue < iNum), szWhat);
}

// One of iNum: a player of a unit, the type of a unit.
inline void loadCheckIndex(int iValue, int iNum, const char* szWhat)
{
	loadCheck((iValue >= 0) && (iValue < iNum), szWhat);
}

// A list of things that each take iBytesEach or more in the save: no longer than what is left of the save.
inline void loadCheckCount(FDataStreamBase* pStream, long long iCount, unsigned int iBytesEach, const char* szWhat)
{
	loadCheck((iCount >= 0) && (iCount <= (long long)(pStream->GetSizeLeft() / iBytesEach)), szWhat);
}

// An array the game writes whole or not at all.
inline void loadCheckSize(int iCount, int iWhole, const char* szWhat)
{
	loadCheck((iCount == 0) || (iCount == iWhole), szWhat);
}

// A plot of the map, or none (CvMap.cpp).
void loadCheckPlot(int iX, int iY, const char* szWhat);

#endif

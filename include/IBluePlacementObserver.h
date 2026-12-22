// Copyright © 2008 CCP ehf.

/* 
	*************************************************************************

	IBluePlacementObserver.h

	Project:   Blue

	Description:   

		Interface to enable other modules to push positions and
		orientation to other modules. Originally for audio2.


	Dependencies:

		Blue

	*************************************************************************
*/

#pragma once
#ifndef _IBLUEPLACEMENTOBSERVER_H_
#define _IBLUEPLACEMENTOBSERVER_H_

#include "Blue.h"

struct Vector3;

// Anchored: trinity dynamic_casts to it on emitters that another library creates (TriObserverLocal's
// observer), and Android compares type_info by address. See BLUE_INTERFACE_ANCHOR in BlueTypes.h.
BLUE_INTERFACE_ANCHORED( IBluePlacementObserver ) : public IRoot
{
	BLUEIMPORT virtual void UpdatePlacement( const Vector3& front_, const Vector3& top_, const Vector3& pos_ ) = 0;

	BLUE_INTERFACE_ANCHOR();
};

struct PositionDescription
{
	float front_x;
	float front_y;
	float front_z;
	float pos_x;
	float pos_y;
	float pos_z;
};

typedef std::vector< PositionDescription > PositionDescriptionVector;

BLUE_INTERFACE( IBlueMultiPlacementObserver ) : public IRoot
{
	BLUEIMPORT virtual void UpdatePlacements( const PositionDescriptionVector& positions ) = 0;
};

#endif

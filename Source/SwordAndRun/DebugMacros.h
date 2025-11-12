#pragma once
#include "DrawDebugHelpers.h"

//Draw Debug Sphere
#define DRAW_SPHERE(Location) if(GetWorld()) DrawDebugSphere(GetWorld(), GetActorLocation(), 25.f, 12, FColor::Red, true);

//Draw a sphere for 5 seconds
#define DRAW_SPHERE_COLOR(Location, Color) if(GetWorld()) DrawDebugSphere(GetWorld(), Location, 8.f, 12, Color, false, 5.f);

//Draw Debug Sphere for a single frame
#define DRAW_SPHERE_SingleFrame(Location) if(GetWorld()) DrawDebugSphere(GetWorld(), Location, 25.f, 12, FColor::Red, false, -1.f);

//Draw Debug Cube
#define DRAW_CUBE(StarLocation, EndLocation) DrawDebugBox(GetWorld(), StarLocation, EndLocation, FColor::Red, true);

//Draw Debug Cube for a single frame
#define DRAW_CUBE_SingleFrame(StarLocation, EndLocation) DrawDebugBox(GetWorld(), StarLocation, EndLocation, FColor::Red, false, -1.f);

//Draw Debug Solid Box (Filled with color)
#define DRAW_SOLID_BOX(StartLocation, EndLocation) if(GetWorld()) DrawDebugSolidBox(GetWorld(), StartLocation, EndLocation, FColor::Red, true);

//Draw Debug Solid Box (Filled with color) for a single frame
#define DRAW_SOLID_BOX_SingleFrame(StartLocation, EndLocation) if(GetWorld()) DrawDebugSolidBox(GetWorld(), StartLocation, EndLocation, FColor::Red, false, -1.f);

//Draw Debug Line
#define DRAW_LINE(StartLocation, EndLocation) if(GetWorld()) DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Blue, true, -1.f, 0, 2.f);

//Draw Debug Line for a single frame
#define DRAW_LINE_SingleFrame(StartLocation, EndLocation) if(GetWorld()) DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Blue, false, -1.f, 0, 2.f);

//Draw Debug Point
#define DRAW_POINT(Location) if(GetWorld()) DrawDebugPoint(GetWorld(), Location, 15.f, FColor::Blue, true);

//Draw Debug Point for a single frame
#define DRAW_POINT_SingleFrame(Location) if(GetWorld()) DrawDebugPoint(GetWorld(), Location, 15.f, FColor::Blue, false, -1.f);

//Draw Debug Vector with point as courtesy
#define DRAW_VECTOR(StartLocation, EndLocation) \
	{ \
		DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Blue, true, -1.f, 0, 2.f); \
		DrawDebugPoint(GetWorld(), EndLocation, 15.f, FColor::Blue, true); \
	}

//Draw Debug Vector with point as courtesy for a single frame
#define DRAW_VECTOR_SingleFrame(StartLocation, EndLocation) \
	{ \
		DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Blue, false, -1.f, 0, 2.f); \
		DrawDebugPoint(GetWorld(), EndLocation, 15.f, FColor::Blue, false, -1.f); \
	}
#pragma once

#include "DrawDebugHelpers.h"
	
#define DRAW_SPHERE(Location) if(GetWorld()) DrawDebugSphere(GetWorld(), Location, 25.f, 12, FColor::Red,true);//Debug Sphere
#define DRAW_SPHERE_COLOR(Location,Color) if(GetWorld()) DrawDebugSphere(GetWorld(), Location, 8.f, 12, Color,false,5.f);//Debug Sphere
#define DRAW_SPHERE_SingleFrame(Location) if(GetWorld()) DrawDebugSphere(GetWorld(), Location, 25.f, 12, FColor::Red,false,-1.f);// 每帧绘制一个

#define DRAW_LINE(StartLocation,EndLocation) if(GetWorld()) DrawDebugLine(GetWorld(),StartLocation,EndLocation,FColor::Red,true,-1,0,1.f);//Debug Line
#define DRAW_LINE_SingleFrame(StartLocation,EndLocation) if(GetWorld()) DrawDebugLine(GetWorld(),StartLocation,EndLocation,FColor::Red,false,-1.f,0,1.f);// 每帧绘制一个

#define DRAW_POINT(Location) if(GetWorld()) DrawDebugPoint(GetWorld(),Location,15.f,FColor::Red,true);//Debug Point
#define DRAW_POINT_SingleFrame(Location) if(GetWorld()) DrawDebugPoint(GetWorld(),Location,15.f,FColor::Red,false,-1.f);// 每帧绘制一个

#define DRAW_BOX(Location,Extent) if(GetWorld()) DrawDebugBox(GetWorld(),Location,Extent,FColor::Red,true);//Debug Box
#define DRAW_BOX_SingleFrame(Location) if(GetWorld()) DrawDebugBox(GetWorld(),Location,Extent,FColor::Red,false,-1.f);// 每帧绘制一个

#define DRAW_VECTOR(StartLocation,EndLocation) if(GetWorld()) \
	{\
		DrawDebugLine(GetWorld(),StartLocation,EndLocation,FColor::Red,true,-1,0,1.f);\
		DrawDebugPoint(GetWorld(),EndLocation,15.f,FColor::Red,true);\
	}
#define DRAW_VECTOR_SingleFreame(StartLocation,EndLocation) if(GetWorld()) \
	{\
		DrawDebugLine(GetWorld(),StartLocation,EndLocation,FColor::Red,false,-1.f,0,1.f);\
		DrawDebugPoint(GetWorld(),EndLocation,15.f,FColor::Red,false,-1.f);\
	}

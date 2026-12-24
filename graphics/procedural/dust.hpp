 Dust Algorithm
================
based on density and turbulence parameter, construct a list of points to test.
test all the points, purterb them if they pass
for efficiency, break up the relevant area into sub-units so that less points are included.
	maybe make it adaptive:  calculate min and max density and only split if max density is greater than the current level.
	
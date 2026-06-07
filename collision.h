#pragma once

class MCirecle;
class Mpoint;

class Collision
{
public:
	virtual ~Collision() = default;

	virtual bool IsOverlap(const MCirecle& a, const MCirecle& b) const = 0;
	virtual bool IsOverlap(const MCirecle& a, const Mpoint& b) const = 0;
};




class CircCylinder  
{
public:
	CircCylinder(float dia,int n);
	virtual ~CircCylinder();
	void Outline();
	void Filled();
	void Filled(float size);
	void Cylinder(float rad, float len);
private:
	float *xpts, *ypts;
	float _n;
	float rad,len;
};



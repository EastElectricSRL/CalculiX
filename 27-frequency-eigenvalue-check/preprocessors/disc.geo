Point(1)={0,0,0};
Point(10)={10,0,0}; Point(20)={50,0,0};
Point(11)={0,10,0}; Point(21)={0,50,0};
Point(12)={-10,0,0}; Point(22)={-50,0,0};
Point(13)={0,-10,0}; Point(23)={0,-50,0};
Circle(10)={10,1,11}; Circle(20)={20,1,21}; Line(30)={10,20};
Circle(11)={11,1,12}; Circle(21)={21,1,22}; Line(31)={11,21};
Circle(12)={12,1,13}; Circle(22)={22,1,23}; Line(32)={12,22};
Circle(13)={13,1,10}; Circle(23)={23,1,20}; Line(33)={13,23};
Curve Loop(1)={30,20,-31,-10}; Plane Surface(1)={1};
Curve Loop(2)={31,21,-32,-11}; Plane Surface(2)={2};
Curve Loop(3)={32,22,-33,-12}; Plane Surface(3)={3};
Curve Loop(4)={33,23,-30,-13}; Plane Surface(4)={4};
Transfinite Curve{10:13,20:23}=4; Transfinite Curve{30:33}=4; Transfinite Surface{1:4}; Recombine Surface{1:4};
Extrude{0,0,3}{Surface{1:4}; Layers{1}; Recombine;}
Mesh.ElementOrder=2; Mesh.SecondOrderIncomplete=1;
Physical Volume("DISC")={1:4};

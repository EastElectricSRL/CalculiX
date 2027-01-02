SetFactory("OpenCASCADE");
Point(1)={0,0,0}; Point(2)={10,0,0}; Point(3)={10,0.866025403784,0.5}; Point(4)={0,0.866025403784,0.5};
Line(1)={1,2}; Line(2)={2,3}; Line(3)={3,4}; Line(4)={4,1}; Curve Loop(1)={1,2,3,4}; Plane Surface(1)={1};
Transfinite Curve{1,3}=11; Transfinite Curve{2,4}=2;
Transfinite Surface{:}; Recombine Surface{:};
Mesh.ElementOrder=2; Mesh.SecondOrderIncomplete=1;

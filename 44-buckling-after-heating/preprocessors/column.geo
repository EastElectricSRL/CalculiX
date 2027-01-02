SetFactory("OpenCASCADE");
Box(1)={0,0,0,1,1,20};
Transfinite Curve{:}=2; Transfinite Curve{1,3,5,7}=11;
Transfinite Surface{:}; Recombine Surface{:}; Transfinite Volume{:};
Mesh.ElementOrder=2; Mesh.SecondOrderIncomplete=1;
Physical Volume("COLUMN")={1};

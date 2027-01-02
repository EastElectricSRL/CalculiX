SetFactory("OpenCASCADE");
Box(1)={0,-2,-2,100,4,4};
Transfinite Curve{:}=2;
Transfinite Curve{9:12}=5;
Transfinite Surface{:}; Recombine Surface{:}; Transfinite Volume{1};
Mesh.ElementOrder=1;
Physical Volume("P")={1};

SetFactory("OpenCASCADE");
Box(1)={0,0,0,0.5,0.1,0.1};
Transfinite Curve{:}=2;
Transfinite Curve{9:12}=6;
Transfinite Surface{:}; Recombine Surface{:}; Transfinite Volume{1};
Mesh.ElementOrder=1;
Physical Volume("P")={1};

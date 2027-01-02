SetFactory("OpenCASCADE");
Box(1)={0,0,0,1,1,1}; Box(2)={0,0,1,1,1,1};
Transfinite Curve{:}=2; Transfinite Surface{:}; Recombine Surface{:}; Transfinite Volume{:};
Mesh.ElementOrder=1;
Physical Volume("LOW")={1}; Physical Volume("UP")={2};

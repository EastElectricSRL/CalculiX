SetFactory("OpenCASCADE");
Rectangle(1)={-1,-1,0,2,2};
Transfinite Curve{:}=2; Transfinite Surface{1}; Recombine Surface{1};
Mesh.ElementOrder=1;
Physical Surface("P")={1};

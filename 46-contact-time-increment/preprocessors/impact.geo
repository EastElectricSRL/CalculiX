SetFactory("OpenCASCADE");
Box(1)={-5,-5,-5,20,20,5}; Box(2)={0,0,0.004,10,10,10};
Transfinite Curve{:}=2;
Transfinite Surface{:}; Recombine Surface{:}; Transfinite Volume{:};
Physical Volume("PLATE")={1}; Physical Volume("CUBE")={2};

SetFactory("OpenCASCADE");
Rectangle(1)={0,0,0,10,2};
Transfinite Curve{1,3}=6; Transfinite Curve{2,4}=2;
Transfinite Surface{:}; Recombine Surface{:};
Mesh.ElementOrder=2; Mesh.SecondOrderIncomplete=1;

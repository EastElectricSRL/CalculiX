SetFactory("OpenCASCADE");
Rectangle(1)={0,-20,0,40,40}; Rectangle(2)={0,60,0,10,10}; Rectangle(3)={0,71,0,10,10};
Transfinite Curve{:}=2; Transfinite Surface{:}; Recombine Surface{:};
Mesh.ElementOrder=1;
Physical Surface("P")={1:3};

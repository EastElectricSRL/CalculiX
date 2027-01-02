SetFactory("OpenCASCADE");
Rectangle(1)={0,0,0,10,1}; Rectangle(2)={0,5,0,7,1};
Transfinite Curve{1,3}=11; Transfinite Curve{5,7}=8; Transfinite Curve{2,4,6,8}=2;
Transfinite Surface{:}; Recombine Surface{:};
Mesh.ElementOrder=1;
Physical Surface("STRIP")={1}; Physical Surface("STIFF")={2};

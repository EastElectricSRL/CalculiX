SetFactory("OpenCASCADE");
Rectangle(1)={0,0,0,2,1}; Rectangle(2)={0,1,0,2,1};
Transfinite Curve{1,3}=3; Transfinite Curve{2,4}=2; Transfinite Curve{5,7}=4; Transfinite Curve{6,8}=2;
Transfinite Surface{:}; Recombine Surface{:};
Mesh.ElementOrder=1; Mesh.SecondOrderIncomplete=1;

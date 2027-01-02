SetFactory("OpenCASCADE");
Rectangle(1)={0,-0.5,0,10,1};
Transfinite Curve{1,3}=11; Transfinite Curve{2,4}=2; Transfinite Surface{1}; Recombine Surface{1};
Mesh.ElementOrder=2; Mesh.SecondOrderIncomplete=1;
Physical Surface("P")={1};

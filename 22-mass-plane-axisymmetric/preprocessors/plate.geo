SetFactory("OpenCASCADE");
Rectangle(1)={0,0,0,2,2};
Transfinite Curve{:}=3; Transfinite Surface{1}; Recombine Surface{1};
Physical Surface("PLATE")={1};
Mesh.SaveGroupsOfNodes=1;

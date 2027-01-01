SetFactory("OpenCASCADE");
Box(1)={0,0,-5,20,20,5}; Box(2)={5,5,0,10,10,5};
Transfinite Curve{1:12}=7; Transfinite Curve{13:24}=5; Transfinite Curve{1,3,5,7}=3; Transfinite Curve{13,15,17,19}=3;
Transfinite Surface{:}; Recombine Surface{:}; Transfinite Volume{:};
Physical Volume("PLATE")={1}; Physical Volume("BLOCK")={2};
Physical Surface("FIX")={5}; Physical Surface("TOP")={12}; Physical Surface("SLV")={11}; Physical Surface("MST")={6};
Mesh.SaveGroupsOfNodes=1;

// quarter ring R=50, width 10; structured second-order quadrilaterals
Point(1)={0,0,0}; Point(2)={50,0,0}; Point(3)={0,50,0};
Circle(1)={2,1,3};
Transfinite Curve{1}=13;
s[]=Extrude{0,0,10}{Curve{1}; Layers{2}; Recombine;};
Physical Surface("EALL")={s[1]};
Physical Curve("X0")={s[2]}; Physical Curve("Y0")={s[3]};
Physical Curve("Z0")={1}; Physical Curve("Z1")={s[0]};
Mesh.ElementOrder=2; Mesh.SecondOrderIncomplete=1; Mesh.SaveGroupsOfNodes=1;

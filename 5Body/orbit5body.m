dat = load('-ASCII','C:\Hierchange5body\5Body\ki.txt')
figure;plot(dat(:,2),dat(:,3),'r',dat(:,4),dat(:,5),'b');

figure;
hold on;
axis([0 2 0 2]);
global mu1;
global mu2;
global mu0;
global c0;
global line;
mu1 = .22222;
mu0 = 0;
mu2 = (0.5-(mu1)-(mu0)/2);
y=0.00001:0.001:0.99;
c0 = 0.02;
l=1;
A1 = (4*((mu1)*(mu2))./(1-y.*y) + 0.5*((mu1)^2+ (mu2)^2./y)+2*(mu0)*((mu1)+(mu2)./y));
A3 = (4*((mu1)*(mu2))./sqrt(1+y.*y) + 0.5*((mu1)^2+ (mu2)^2./y)+2*(mu0)*((mu1)+(mu2)./y));
A2 = (4*((mu1)*(mu2))./(1-y.*y) + 0.5*((mu2)^2+ (mu2)^2./y)+2*(mu0)*((mu2)+(mu1)./y));
A4 = (4*((mu1)*(mu2))./sqrt(1+y.*y) + 0.5*((mu2)^2+ (mu2)^2./y)+2*(mu0)*((mu2)+(mu1)./y));
c1max = (mu1 + mu2*y.*y).*A1.*A1;
c1min = (mu1 + mu2*y.*y).*A2.*A2;
c2max = (mu2 + mu1*y.*y).*A3.*A3;
c2min = (mu2 + mu1*y.*y).*A4.*A4;

r1 = 0.5*A1.*(1 + sqrt(1 - c0./c1max));

rr1 = 0.5*A1.*(1 - sqrt(1 - c0./c1max));

rv2 = 0.5*A2.*(1 + sqrt(1 - c0./c1min));

rrv2 = 0.5*A2.*(1 - sqrt(1 - c0./c1min));

r1m = 0.5*A3.*(1 + sqrt(1 - c0./c2max));

rr1m = 0.5*A3.*(1 - sqrt(1 - c0./c2max));

rv2m = 0.5*A4.*(1 + sqrt(1 - c0./c2min));

rrv2m =  0.5*A4.*(1 - sqrt(1 - c0./c2min));
r2 = y.*r1;

rr2 = y.*rr1;

rv1 = y.*rv2;

rrv1 = y.*rrv2;
line = y.*l

E0=0.07; 
plot(r1,r2,'r-',rr1,rr2,'b-',rv1,rv2,'g-',rrv1,rrv2,'k-');
plot(E0.*sqrt(dat(:,2).*dat(:,2)+dat(:,3).*dat(:,3)),E0.*sqrt(dat(:,4).*dat(:,4)+dat(:,5).*dat(:,5)),'b');
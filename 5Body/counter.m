%dat = load('-ASCII','D:\Hierchange5body\5Body\ResultsMostRestricted5Body\E0 = 0.07C0 = R2.txt')
dat = load('-ASCII','C:\Hierchange5body\5Body\stares.txt')

counter1213 = 0;
counter1214= 0;
counter1223 = 0;
counter1312 = 0;
counter1314 = 0;
counter1323 = 0;
counter1412 = 0;
counter1413 = 0
counter1423 = 0;
counter2312 = 0;
counter2313 = 0;
counter2314 = 0;
t12 = 0;
t13 = 0;
t14 = 0;
t23 = 0;
for i=1:length(dat)
    counter1213 = (counter1213 +dat(i,4));
    counter1214 = (counter1214 +dat(i,5));
    counter1223 = (counter1223 +dat(i,6));
    counter1312 = (counter1312 +dat(i,7));
    counter1314 = (counter1314 +dat(i,8));
    counter1323 = (counter1323 +dat(i,9));
    counter1412 = (counter1412 +dat(i,10));
    counter1413 = (counter1413 +dat(i,11));
    counter1423 = (counter1423 +dat(i,12));
    counter2312 = (counter2312 +dat(i,13));
    counter2313 = (counter2313 +dat(i,14));
    counter2314 = (counter2314 +dat(i,15));
    t12 = (t12 + dat(i,16));
    t13 = (t13 + dat(i,17));
    t14 = (t14 + dat(i,18));
    t23 = (t23 + dat(i,19));
    TotalHierchanges = (counter1213 +counter1214 +counter1223 + counter1312 + counter1314 + counter1323 + counter1412 + counter1413 + counter1423 + counter2312 + counter2313 + counter2314);
end
    
    counter1213
    counter1214 
    counter1312 
    counter1314 
    counter1323 
    counter1412 
    counter1413 
    counter1423 
    counter2312 
    counter2313 
    counter2314 
    t12 
    t13 
    t14 
    t23 
    TotalHierchanges

      SUBROUTINE FORCE(X,V,TM,F,UM)
C  This is the FORCE subroutine for a five body 
C  coplanar integration in barycentric coordinates.
C  The 5 bodies have M(1)...M(5)
C  It is FORCE.FOR
      IMPLICIT REAL*8 (A-H,O-Z)
      DIMENSION X(10),V(10),F(8),M(5),RH(5,5), UM(5)

      DO 10 N=1,5
         J=(N-1)*2+1
         IF(N.EQ.5)  GO TO 10
         NA=N+1
         DO 9 L=NA,5
            K=(L-1)*2+1
            RH(N,L)=1.D0/DSQRT((X(J)-X(K))**2+
     A         (X(J+1)-X(K+1))**2)**3
            RH(L,N)=RH(N,L)
   9     CONTINUE 
  10  CONTINUE
      DO 20 N=1,5
         J=(N-1)*2+1
         F(J  )= 0.D0
         F(J+1)= 0.D0
         DO 30 L=1,5
            IF(L.EQ.N) GO TO 30
            K=(L-1)*2+1
            F(J  )=F(J  )+UM(L)*(X(K  )-X(J  ))*RH(N,L)
            F(J+1)=F(J+1)+UM(L)*(X(K+1)-X(J+1))*RH(N,L)
  30     CONTINUE
  20  CONTINUE
      RETURN
      END

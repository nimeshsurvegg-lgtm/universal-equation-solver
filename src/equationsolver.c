#include <stdio.h>
#include <math.h>
#include <string.h>

typedef struct { double r, i; } C;
C c(double r,double i){ C x={r,i}; return x; }
C add(C a,C b){ return c(a.r+b.r,a.i+b.i); }
C sub(C a,C b){ return c(a.r-b.r,a.i-b.i); }
C mul(C a,C b){ return c(a.r*b.r-a.i*b.i,a.r*b.i+a.i*b.r); }
C divc(C a,C b){ double d=b.r*b.r+b.i*b.i; return c((a.r*b.r+a.i*b.i)/d,(a.i*b.r-a.r*b.i)/d); }

void L1(double a,double b){
    if(a==0){ printf("Invalid: a=0\n"); return; }
    printf("Solution: x = %lf\n", -b/a);
}

void L2(double m[2][3]){
    double D = m[0][0]*m[1][1] - m[0][1]*m[1][0];
    if(D == 0){ printf("No unique solution\n"); return; }
    double Dx = (m[0][2]*m[1][1] - m[0][1]*m[1][2]);
    double Dy = (m[0][0]*m[1][2] - m[0][2]*m[1][0]);
    printf("Solution: x=%lf  y=%lf\n", Dx/D, Dy/D);
}

double det3(double a[3][3]){
    return  a[0][0]*(a[1][1]*a[2][2]-a[1][2]*a[2][1])
          - a[0][1]*(a[1][0]*a[2][2]-a[1][2]*a[2][0])
          + a[0][2]*(a[1][0]*a[2][1]-a[1][1]*a[2][0]);
}

void L3(double m[3][4]){
    double A[3][3], A1[3][3], A2[3][3], A3[3][3];

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            A[i][j] = m[i][j];
            A1[i][j] = (j==0 ? m[i][3] : m[i][j]);
            A2[i][j] = (j==1 ? m[i][3] : m[i][j]);
            A3[i][j] = (j==2 ? m[i][3] : m[i][j]);
        }
    }

    double D = det3(A);
    if(D==0){ printf("No unique solution\n"); return; }

    printf("Solution: x=%lf y=%lf z=%lf\n",
           det3(A1)/D, det3(A2)/D, det3(A3)/D);
}

void QD(double a,double b,double c){
    if(a==0){ L1(b,c); return; }

    double D=b*b-4*a*c;
    if(D>=0){
        printf("Real roots:\n%lf\n%lf\n",
               (-b+sqrt(D))/(2*a),
               (-b-sqrt(D))/(2*a));
    } else {
        printf("Complex roots:\n%lf ± %lfi\n",
               -b/(2*a), sqrt(-D)/(2*a));
    }
}

void CU(double a,double b,double c,double d){
    if(a==0){ QD(b,c,d); return; }

    b/=a; c/=a; d/=a;

    double Q = (3*c - b*b)/9;
    double R = (9*b*c - 27*d - 2*b*b*b)/54;
    double D = Q*Q*Q + R*R;

    if(D >= 0){
        double S = cbrt(R + sqrt(D));
        double T = cbrt(R - sqrt(D));
        printf("Roots:\n%lf\n%lf\n%lf\n",
               -b/3 + S + T,
               -b/3 - (S+T)/2,
               -b/3 - (S+T)/2);
    } else {
        double th = acos(R / sqrt(-Q*Q*Q));
        double r = 2 * sqrt(-Q);
        printf("Roots:\n%lf\n%lf\n%lf\n",
               r*cos(th/3)-b/3,
               r*cos((th+2*M_PI)/3)-b/3,
               r*cos((th+4*M_PI)/3)-b/3);
    }
}

C poly_eval(int n,double *coef,C x){
    C s=c(0,0);
    for(int i=n;i>=0;i--)
        s=add(mul(s,x),c(coef[i],0));
    return s;
}

void solve_poly(int n,double *a){
    C r[11];
    for(int i=0;i<n;i++)
        r[i] = c(cos(2*M_PI*i/n), sin(2*M_PI*i/n));

    for(int t=0;t<700;t++)     // reduced iterations -> avoids timeout
        for(int i=0;i<n;i++){
            C p = poly_eval(n,a,r[i]);
            C d = c(1,0);
            for(int j=0;j<n;j++)
                if(i!=j) d = mul(d, sub(r[i],r[j]));
            r[i] = sub(r[i], divc(p,d));
        }

    printf("Roots:\n");
    for(int i=0;i<n;i++)
        printf("%lf  %+lfi\n", r[i].r, r[i].i);
}

void readFile(){
    FILE *f=fopen("input.txt","r");
    if(!f){ printf("File 'input.txt' not found!\n"); return; }

    char t[5];

    while(fscanf(f,"%s",t)!=EOF){
        if(!strcmp(t,"L1")){
            double a,b;
            fscanf(f,"%lf %lf",&a,&b);
            L1(a,b);
        }
        else if(!strcmp(t,"L2")){
            double m[2][3];
            for(int i=0;i<2;i++)
                fscanf(f,"%lf %lf %lf",&m[i][0],&m[i][1],&m[i][2]);
            L2(m);
        }
        else if(!strcmp(t,"L3")){
            double m[3][4];
            for(int i=0;i<3;i++)
                fscanf(f,"%lf %lf %lf %lf",&m[i][0],&m[i][1],&m[i][2],&m[i][3]);
            L3(m);
        }
        else if(!strcmp(t,"QD")){
            double a,b,c;
            fscanf(f,"%lf %lf %lf",&a,&b,&c);
            QD(a,b,c);
        }
        else if(!strcmp(t,"CU")){
            double a,b,c,d;
            fscanf(f,"%lf %lf %lf %lf",&a,&b,&c,&d);
            CU(a,b,c,d);
        }
        else if(t[0]=='P'){ // P4 to P10
            int n = t[1] - '0';
            double a[11];
            for(int i=0;i<=n;i++)
                fscanf(f,"%lf",&a[i]);
            solve_poly(n,a);
        }
    }
    fclose(f);
}

int main(){
    int ch;
    while(1){
        printf("\n===== UNIVERSAL EQUATION SOLVER =====\n");
        printf("1. Linear (1 variable)\n");
        printf("2. Linear (2 variable)\n");
        printf("3. Linear (3 variable)\n");
        printf("4. Quadratic\n");
        printf("5. Cubic\n");
        printf("6. Polynomial (degree 4–10)\n");
        printf("7. Read from file\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&ch);

        if(ch==1){
            double a,b;
            printf("Format: ax + b = 0\nEnter a b: ");
            scanf("%lf %lf",&a,&b);
            L1(a,b);
        }
        else if(ch==2){
            double m[2][3];
            printf("Format:\na1x+b1y=c1\na2x+b2y=c2\n");
            printf("Enter row1 (a1 b1 c1): ");
            scanf("%lf %lf %lf",&m[0][0],&m[0][1],&m[0][2]);
            printf("Enter row2 (a2 b2 c2): ");
            scanf("%lf %lf %lf",&m[1][0],&m[1][1],&m[1][2]);
            L2(m);
        }
        else if(ch==3){
            double m[3][4];
            printf("Format: ax+by+cz=d\n");
            for(int i=0;i<3;i++){
                printf("Row %d (a b c d): ",i+1);
                scanf("%lf %lf %lf %lf",&m[i][0],&m[i][1],&m[i][2],&m[i][3]);
            }
            L3(m);
        }
        else if(ch==4){
            double a,b,c;
            printf("Format: ax^2 + bx + c = 0\n");
            scanf("%lf %lf %lf",&a,&b,&c);
            QD(a,b,c);
        }
        else if(ch==5){
            double a,b,c,d;
            printf("Format: ax^3+bx^2+cx+d=0\n");
            scanf("%lf %lf %lf %lf",&a,&b,&c,&d);
            CU(a,b,c,d);
        }
        else if(ch==6){
            int n;
            printf("Degree (4–10): ");
            scanf("%d",&n);
            double a[11];
            printf("Enter coefficients a0 a1 a2 ... an:\n");
            for(int i=0;i<=n;i++) scanf("%lf",&a[i]);
            solve_poly(n,a);
        }
        else if(ch==7){
            readFile();
        }
        else if(ch==8){
            return 0;
        }
        else printf("Invalid choice!\n");
    }
}

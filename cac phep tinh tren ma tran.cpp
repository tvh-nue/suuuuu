//Tinh luy thua kha de, dung y nhu tinh luy thua so thuc, em chua nghi ra thuat toan cho tri rieng nen tam thoi chua lam a
//Tinh det thi that ra khu gauss cung la 1 buoc nho trong cong cuoc tinh mat nghich dao nen bo qua, em chi lam phep chua

#include<bits/stdc++.h>
using namespace std;

//HAM TINH TONG
void cong_mat(double **a,double **b, int col1, int col2, int row1, int row2 ) 
{
	if((row1==row2)&&(col1==col2)) 
	{
		double **c;
		c=new double*[row1];
		for(int i=0; i<row1; i++)
		{
			c[i]=new double[col1];
		}
		
		for(int i=0;i<row1; i++) 
		{
			for(int j=0;j<col1; j++) 
			{
				c[i][j]=a[i][j]+b[i][j];
			}
		}
		for(int i=0; i<row1; i++) 
		{
			for(int j=0; j<col1; j++) {
				cout<<c[i][j]<<" ";
			}
			cout<<endl;
		}
		for(int i=0; i<row1; i++)
		{
			delete[] c[i];
		}
		delete[] c;
	}
	else
	{
		cout<<"Khong the tinh tong hai ma tran khac co"<<endl;
	}
	
}

//HAM NHAN HAI MA TRAN
void nhan_mat(double **a,double **b, int col1, int col2, int row1, int row2)
{
	if(col1==row2) 
	{
		//tao mang row1, col2
		double **c; 
		c=new double*[row1];
		for(int i=0; i<row1; i++) 
		{
			c[i]=new double[col2];
		}
		//Tao mang chua bang0
		for(int i=0; i<row1; i++) 
		{
			for(int j=0; j<col2; j++) 
			{
				c[i][j]=0;
			}
		}
		for(int i=0; i<row1; i++) 
		{
			for(int j=0; j<col2; j++) 
			{
				for(int k=0; k<col1; k++) 
				{
					c[i][j]=c[i][j]+a[i][k]*b[k][j];
				}
			}
		}

		for(int i=0; i<row1; i++)
		{
			for(int j=0;j<col2; j++)
			{
				cout<<c[i][j]<<" ";
			}
			cout<<endl;
		}
		for(int i=0; i<row1; i++)
		{
		delete[] c[i];
		}
			delete[] c;
	}
	else
	{
		cout<<"Khong the thuc hien phep nhan ma tran A*B!"<<endl;
	}
}

//Chia ma tran
void chia_mat(double **v, double **u, int col1, int col2, int row1, int row2)
{
	//tinh kha nghich truoc xong moi chia:v (row2 2*col2)
	double **c; 
	c=new double*[row2];
	for(int i=0; i<row2; i++)
	{
		c[i]=new double[2*col2];
	}
	
	for(int i=0; i<row2; i++)
	{
		for(int j=0; j<col2; j++)
		{
			c[i][j]=u[i][j];
		}
		for(int j=col2; j<2*col2; j++)
		{
			c[i][j]=(j-col2==i) ?1:0;
		}
	}
	//Gio di khu Gauss
	for(int i=0; i<col2 ; i++)
	{
		double max_val=fabs(c[i][i]);
		int pivot=i;
		for(int j=i; j<row2; j++) 
		{
			if(max_val<fabs(c[j][i])) 
			{
				max_val=fabs(c[j][i]);
				pivot=j;
			}	
		}

		if(max_val==0) {
			cout<<"Khong the thuc hien phep chia"<<endl;
			for(int i=0; i<row2; i++)
			{
				delete[] c[i];
			}
			delete[] c;
			return;
		}
		else{
			if(pivot!=i) 
			{
				for(int k=0; k<2*col2; k++) 
				{
					swap(c[i][k],c[pivot][k]);
				}
			}
			max_val=c[i][i];
			for(int k=0; k<2*col2; k++) //khu cac hang
			{
				c[i][k]=c[i][k]/max_val;
			}
			for(int k=0; k<row2; k++)
			{
				if(k!=i)
				{
					double r=c[k][i]; //he so nhan
					for(int u=0; u<2*col2; u++)
					{
						c[k][u]-=r*c[i][u];
					}
				}
			}
		}
	}
	//Cop ra ma tran nghich dao
	double **inv_u;
	inv_u=new double*[row2];
	for(int i=0; i<row2; i++)
	{
		inv_u[i]=new double[col2];
	}
	
	for(int i=0; i<row2; i++) 
	{
		for(int j=0; j<col2; j++) 
		{
			inv_u[i][j]=c[i][j+col2];
		}
	}
	for(int i=0; i<row2; i++)
	{
		delete[] c[i];
	}
	delete[] c;

	if(col1==row2) {
		nhan_mat(v, inv_u, col1, col2, row1, row2);
	}
	else{
		cout<<"Khong the thuc hien phep chia"<<endl;
	}
	for(int i=0; i < row2; i++) 
	{
        delete[] inv_u[i];
    }
    delete[] inv_u;	
}


int main() 
{
	double **a, **b;
	int col1, col2, row1, row2;
	//Nhap ma tran A
	cout<<"Nhap kich co cua ma tran A_mxn(so hang truoc, so cot sau):";
	cin>>row1>>col1;
	a = new double*[row1];
	for(int i=0; i<row1; i++)
	{
		a[i] = new double[col1];
	}
	cout<<"Nhap ma tran A:"<<endl;
	for(int i=0; i<row1; i++) 
	{
		for(int j=0; j<col1; j++) 
		{
			cin>>a[i][j];
		}
	}
	//Nhap ma tran B
	cout<<"Nhap kich co cua ma tran B_mxn(so hang truoc, so cot sau):";
	cin>>row2>>col2;
	b = new double*[row2];
	for(int i=0; i<row2; i++)
	{
		b[i] = new double[col2];
	}
	cout<<"Nhap ma tran B:"<<endl;;
	for(int i=0; i<row2; i++) 
	{
		for(int j=0; j<col2; j++) 
		{
			cin>>b[i][j];
		}
	}
	cout<<endl;
	cout<<"Tong hai ma tran A va B la:"<<endl;
		cong_mat(a,b,col1,col2,row1,row2);
	cout<<"Tich hai ma tran A va B (A.B) la:"<<endl;
		nhan_mat(a,b,col1,col2,row1,row2);
	cout<<"Chia ma tran A cho B duoc ket qua la:"<<endl;
		chia_mat(a,b,col1,col2,row1,row2);
	for(int i=0; i<row1; i++)
	{
		delete[] a[i];
	}
	delete[] a;
	for(int i=0; i<row2; i++)
	{
		delete[] b[i];
	}
	delete[] b;
}




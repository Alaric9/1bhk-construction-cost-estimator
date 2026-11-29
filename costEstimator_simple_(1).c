#include <stdio.h>


/*

`len`: Length;
 `w`: Width;
  `h`: Height;
   `t`: Thickness;
    `da`: Door Area;
     `wa`: Window Area;
      `slt`: Slab Thickness;
       `fa`: Floor Area;
        `cl`: Column Length;
         `cw`: Column Width;
          `ft`: Footing Thickness;
           `nOfColumns`: Number of Columns;
            `ftype`: Foundation Type;
             `wallS`: Wall Surface Area;
              `wallC`: Wall Concrete/Volume;
               `slabC`: Slab Concrete/Volume;
                `colC`: Column Concrete/Volume;
                 `ftC`: Footing Concrete/Volume;
                  `totalC`: Total Concrete/Volume;
                   `dry`: Dry Volume;
                    `area`: Area;
                     `goods`: Materials;
                      `units`: Units of measurement;
                       `qty`: Quantity;
                        `rate`: Rate/Price;
                         `ext`: Extended Cost;
                          `sum`: Sum/Total;
                           `j`: Loop counter.*/
                           
int main() { // House size
  
      float len,
           w,
           h,
           t,
           da,
           wa,
           slt,
           fa,
           cl,
           cw,
           ft;
      int nOfColumns,
          ftype;

      // Workings

      float wallS,
           wallC,
           slabC,
           colC,
           ftC,
           totalC,
           dry,
           area;

      // Goods, unit rates etc.

      char goods[7][20] = {"Cement", "Sand", "Coarse Aggregate", "Bricks", "Steel", "Flooring", "Paint"};
      
      char units[7][10] = {"bags", "m^3", "m^3", "no", "kg", "sq.ft", "ltrs"};
    
      float qty[7], rate[7], ext[7];
      
      float sum = 0;
    
      int j;
    
      printf("\t\t1BHK Construction Items and Estimate\n");
      printf("\n House Length (ft) : "); scanf("%f",&len); 
      printf("\t  Width      (ft) : "); scanf("%f",&w);  
      printf("\t Height     (ft) : "); scanf("%f",&h);  
      printf("\t Thickness  (ft) : "); scanf("%f",&t);  
      printf("\t #Columns   (no) : "); scanf("%d",&nOfColumns); 
      printf("\t Length     (ft) : "); scanf("%f",&cl);  
      printf("\t Width      (ft) : "); scanf("%f",&cw);  
      printf("\t Door Area    (sq.ft) : "); scanf("%f",&da); 
      printf("\t Window Area  (sq.ft) : "); scanf("%f",&wa); 
      printf("\t Footing Thickness (ft) : "); scanf("%f",&ft);  
      printf("\t Floor Area (sq.ft) : "); scanf("%f",&fa); 
      printf("\t Slab Thickness (ft) : "); scanf("%f",&slt);
      printf("\t Foundation type (1=Isolated,2=Strip) : "); scanf("%d",&ftype);


      if (len <= 0 || w <= 0 ||
          h <= 0 || t <= 0 || slt <= 0 || fa < 0 ||
          nOfColumns <= 0 || cl <= 0 || cw <= 0 || ft <= 0 ||
          da < 0 || wa < 0 || (ftype != 1 && ftype != 2))
{
printf("\nInvalid input. Please enter valid figures.\n");
return 0;
}

wallS = 2 * (len + w) * h;
wallS -= da + wa;
wallC = t * wallS;

if (wallS <= 0 || fa > (len * w))
{
printf("\nInvalid: door, window and/or flooring area too large. \n");
return 0;
}

slabC = len * w * slt;
colC = nOfColumns * cl * cw * h;

if (ftype == 1)
{
ftC = nOfColumns * 4 * 4 * ft;
}
else
{
ftC = 2 * (len + w) * (3 * t) * ft;
}

totalC = (slabC + colC + ftC) / 35.3147;
	dry = totalC * 1.54;
	area = wallS;

	/* Quantities required of each item	*/

	qty[0] = dry / 7 / 0.0347;	//Cement
	qty[1] = dry * 2 / 7;		//Sand
	qty[2] = dry * 4 / 7;		//Aggregates
	qty[3] = (wallC / 35.3147) / 0.002 * 1.05;	//Bricks
	qty[4] = totalC * 78.5;	//Steel
	qty[5] = fa * 1.10;		//Flooring
	qty[6] = (area * 2.0) / 100;	//Paint

	printf("\nPrice of each of these items?\n");

	for (j = 0; j < 7; j++) {
		printf("%-20s per %s Rs: ", goods[j], units[j]);
		scanf("%f", &rate[j]);
		ext[j] = rate[j] * qty[j];
		sum += ext[j];
	}

	printf("\n%-12s %12s %8s %12s %14s\n", "Material", "Qty", "Unit", "Price", "Cost Rs.");
	for (j = 0; j < 7; j++)
		printf("%-12s %12.2f %8s %12.2f %14.2f\n", goods[j], qty[j], units[j], rate[j], ext[j]);

	printf("So the cost of the materials required is Rs %12.2f\n", sum);
	printf("(This is only an indicative figure)\n");
	return 0;
}

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MATERIALS 100

typedef struct {
    char matId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
} Material;
Material materials[MAX_MATERIALS];
int materialCount=0;
void sampleData(){
	int i;
	Material m[10]={
	{"001","Fe","KG",1,1},
	{"002","Cu","KG",10,0},
	{"000","Zn","KG",109,1},
	{"003","Ag","KG",90,0},
	{"004","F","KG",60,1},
	{"005","C","KG",800,1},
	{"006","H","KG",560,1},
	{"007","He","KG",110,0},
	{"008","B","KG",12,0},
	{"009","Li","KG",40,0},
	};
	for (i=0; i<9; i++) {
		materials[materialCount++] = m[i];
		
	}
}

int isMatIdExists(char *matId) {
	int i;
    for (i = 0; i < materialCount; i++) {
        if (strcmp(materials[i].matId, matId) == 0) {
            return 1;
        }
    }
    return 0;
}

int findMaterial(char *matId) {
	int i;
    for (i = 0; i < materialCount; i++) {
        if (strcmp(materials[i].matId, matId) == 0) {
            return i;
        }
    }
    return -1;
}

void inputString(char *buffer, int size, const char *prompt, int allowEmpty) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) == NULL) continue;
        buffer[strcspn(buffer, "\n")] = 0; 

        if (!allowEmpty && strlen(buffer) == 0) {
            printf("Khong hop le, hay nhap lai!\n");
            continue;
        }
        break;
    }
}

int inputInt(const char *prompt, int allowNegative) {
    char buffer[20];
    int value;
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;
        if (sscanf(buffer, "%d", &value) != 1) {
            printf("Khong hop le, hay nhap lai!\n");
            continue;
        }
        if (!allowNegative && value < 0) {
            printf("Phai >= 0!\n");
            continue;
        }
        break;
    }
    return value;
}

//--------------------F01
void createMaterial() {
    printf("\n===== THEM VAT TU MOI =====\n");

    if (materialCount >= MAX_MATERIALS) {
        printf("Kho da day!\n");
        return;
    }

    Material m;

    while (1) {
        inputString(m.matId, sizeof(m.matId), "Nhap ma vat tu: ", 0);
        if (isMatIdExists(m.matId)) {
            printf("Ma vat tu da ton tai!\n");
            continue;
        }
        break;
    }

    inputString(m.name, sizeof(m.name), "Nhap ten vat tu: ", 0);
    m.qty = inputInt("Nhap so luong: ", 0);
    inputString(m.unit, sizeof(m.unit), "Nhap don vi: ", 0);
    m.status = 1;

    materials[materialCount++] = m;

    printf("\n=> Them vat tu thanh cong!\n");
}

//--------------------F02
void updateMaterial() {
    printf("\n===== CAP NHAT VAT TU =====\n");

    char matId[10];
    inputString(matId, sizeof(matId), "Nhap ma vat tu can cap nhat: ", 0);

    int idx = findMaterial(matId);
    if (idx == -1) {
        printf("Vat tu khong ton tai!\n");
        return;
    }

    Material *m = &materials[idx];

    printf("\nThong tin hien tai:\n");
    printf("Ma: %s\nTen: %s\nDon vi: %s\nSo luong: %d\n", m->matId, m->name, m->unit, m->qty);

    printf("\n--- Nhap thong tin moi ---\n");

    char newName[50];
    inputString(newName, sizeof(newName), "Ten moi (Enter de giu nguyen): ", 1);
    if (strlen(newName) > 0) strcpy(m->name, newName);

    char buffer[20];
    printf("So luong moi (-1 de giu nguyen): ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        int newQty;
        if (sscanf(buffer, "%d", &newQty) == 1 && newQty != -1) {
            if (newQty >= 0) m->qty = newQty;
            else printf("So luong phai >= 0! Giu nguyen.\n");
        }
    }

    char newUnit[10];
    inputString(newUnit, sizeof(newUnit), "Don vi moi (Enter de giu nguyen): ", 1);
    if (strlen(newUnit) > 0) strcpy(m->unit, newUnit);

    printf("\n=> Cap nhat thanh cong!\n");
}

//--------------------F03
void manageMaterialStatus() {
    printf("\n===== QUAN LY TRANG THAI VAT TU =====\n");

    char matId[10];
    inputString(matId, sizeof(matId), "Nhap ma vat tu can doi trang thai: ", 0);

    int idx = findMaterial(matId);
    if (idx == -1) {
        printf("\nVat tu khong ton tai!\n");
        return;
    }

    Material *m = &materials[idx];

    printf("\nThong tin vat tu:\nMa: %s\nTen: %s\nTrang thai hien tai: %s\n",
           m->matId, m->name, m->status == 1 ? "Con su dung" : "Het han su dung");

    if (m->status == 1) {
        m->status = 0;
        printf("\n=> Doi trang thai vat tu '%s' thanh cong!\nTrang thai moi: Het han su dung (Locked)\n", m->matId);
    } else {
        printf("\nVat tu nay da bi khoa truoc do!\n");
    }
}

//--------------------F04
void searchMaterial() {
    printf("\n===== TIM KIEM VAT TU =====\n");
    
    printf("Chon loai tim kiem:\n");
    printf("1. Tim theo ma vat tu (chinh xac)\n");
    printf("2. Tim theo ten vat tu (gan dung)\n");
    printf("Chon: ");
    
    int choice = inputInt("", 1);
    
    if (choice == 1) {
        char matId[10];
        inputString(matId, sizeof(matId), "Nhap ma vat tu can tim: ", 0);
        
        int idx = findMaterial(matId);
        
        if (idx != -1) {
            Material *m = &materials[idx];
            printf("\n--- Tim thay vat tu ---\n");
            printf("Ma: %s\n", m->matId);
            printf("Ten: %s\n", m->name);
            printf("Don vi: %s\n", m->unit);
            printf("So luong: %d\n", m->qty);
            printf("Trang thai: %s\n", m->status == 1 ? "Con su dung" : "Het han su dung");
        } else {
            printf("\nKhong tim thay vat tu!\n");
        }
        
    } else if (choice == 2) {
        char name[50];
        inputString(name, sizeof(name), "Nhap ten vat tu can tim: ", 0);
        
        int found = 0;
        
        printf("\n--- Ket qua tim kiem ---\n");
        int i;
        
        for (i = 0; i < materialCount; i++) {
            if (strstr(materials[i].name, name) != NULL) {
                if (found == 0) {
                    printf("%-10s %-30s %-10s %-10s %-15s\n", 
                           "Ma VT", "Ten VT", "Don vi", "So luong", "Trang thai");
                    printf("-------------------------------------------------------------------\n");
                }
                
                found++;
                printf("%-10s %-30s %-10s %-10d %-15s\n",
                       materials[i].matId,
                       materials[i].name,
                       materials[i].unit,
                       materials[i].qty,
                       materials[i].status == 1 ? "Con su dung" : "Het han");
            }
        }
        
        if (found == 0) {
            printf("Khong tim thay vat tu nao!\n");
        } else {
            printf("\nTong so: %d vat tu\n", found);
        }
        
    } else {
        printf("Lua chon khong hop le!\n");
    }
}

//--------------------F05
void listMaterials() {
    printf("\n===== DANH SACH VAT TU =====\n");
    
    if (materialCount == 0) {
        printf("Danh sach vat tu rong!\n");
        return;
    }
    
    int itemPerPage = 5;
    int totalPages = (materialCount + itemPerPage - 1) / itemPerPage;
    int currentPage = 1;

    while (1) {
        int startIndex = (currentPage - 1) * itemPerPage;
        int endIndex = startIndex + itemPerPage;
        if (endIndex > materialCount) {
            endIndex = materialCount;
        }
        
        printf("\n--- Trang %d/%d ---\n", currentPage, totalPages);
        printf("%-10s %-30s %-10s %-10s %-15s\n", 
               "Ma VT", "Ten VT", "Don vi", "So luong", "Trang thai");
        printf("-----------------------------------------------------------------------------\n");
        int i;
        for (i = startIndex; i < endIndex; i++) {
            printf("%-10s %-30s %-10s %-10d %-15s\n",
                   materials[i].matId,
                   materials[i].name,
                   materials[i].unit,
                   materials[i].qty,
                   materials[i].status == 1 ? "Con su dung" : "Het han");
        }
        
        printf("\nTong so: %d vat tu\n", materialCount);
        
        if (totalPages > 1) {
            printf("\nNhap trang (1-%d) hoac 0 de thoat: ", totalPages);
            int page = inputInt("", 1);
            
            if (page == 0) {
                break;
            }
            
            if (page >= 1 && page <= totalPages) {
                currentPage = page;
            } else {
                printf("Trang khong hop le!\n");
            }
        } else {
            break;
        }
    }
}

//--------------------F06
void sortMaterials() {
    printf("\n===== SAP XEP DANH SACH VAT TU =====\n");
    
    if (materialCount == 0) {
        printf("Danh sach vat tu rong!\n");
        return;
    }
    
    printf("Chon kieu sap xep:\n");
    printf("1. Sap xep theo ten (A-Z)\n");
    printf("2. Sap xep theo so luong (Tang dan)\n");
    printf("Chon: ");
    
    int choice = inputInt("", 1);
    
// ----------------------- Selection Sort ------------------------
	if (choice == 1) {
		int i;
		int j=i-1;
    	for(i=0;i< materialCount;i++ ){
    		Material m= materials[i];
    		
    		while (j>=0 && strcmp(materials[j].name, m.name)>0) {
    			materials[j+1] = materials[j];
    			j--;
			}
			materials[j+1] = m;
		}
    	printf("\n=> Sap xep theo ten thanh cong!");
    	
	} else if (choice==2) {
		int i;
		for (i=0; i< materialCount; i++){
		
		int j=i-1;
    		Material m = materials[i];
    		
    		while (j>=0 && materials[j].qty > m.qty) {
    			materials[j+1] = materials[j];
    			j--;
			}
			materials[j+1] = m;
	    }
	    printf("\n=> Sap xep theo so luong thanh cong!");
    } else {
    	printf("Lua chon khong hop le");
    	return;
}



//   --------------------------- Bubble SORT --------------------------------
//    if (choice == 1) {
//        int i, j;
//        for (i = 0; i < materialCount - 1; i++) {
//            for (j = 0; j < materialCount - i - 1; j++) {
//                if (strcmp(materials[j].name, materials[j + 1].name) > 0) {
//                    Material temp = materials[j];
//                    materials[j] = materials[j + 1];
//                    materials[j + 1] = temp;
//                }
//            }
//        }
//        printf("\n=> Sap xep theo ten thanh cong!\n");
//        
//    } else if (choice == 2) {
//        int i, j;
//        for (i = 0; i < materialCount - 1; i++) {
//            for (j = 0; j < materialCount - i - 1; j++) {
//                if (materials[j].qty > materials[j + 1].qty) {
//                    Material temp = materials[j];
//                    materials[j] = materials[j + 1];
//                    materials[j + 1] = temp;
//                }
//            }
//        }
//        printf("\n=> Sap xep theo so luong thanh cong!\n");
//        
//    } else {
//        printf("Lua chon khong hop le!\n");
//        return;
//    }

//---------------------------- Quick SORT -------------------------------
// if( choice == 1) {}
//
//
//
//
//
//

    printf("\n--- Danh sach sau khi sap xep ---\n");
    printf("%-10s %-30s %-10s %-10s %-15s\n", 
           "Ma VT", "Ten VT", "Don vi", "So luong", "Trang thai");
    printf("-----------------------------------------------------------------------------\n");
    int i;
    for (i = 0; i < materialCount; i++) {
        printf("%-10s %-30s %-10s %-10d %-15s\n",
               materials[i].matId,
               materials[i].name,
               materials[i].unit,
               materials[i].qty,
               materials[i].status == 1 ? "Con su dung" : "Het han");
    }
}

void menu() {
    printf("\n==============================\n");
    printf("||       QUAN LY VAT TU     ||\n");
    printf("||==========================||\n");
    printf("|| 1.Them vat tu moi        ||\n");
    printf("|| 2.Cap nhat vat tu        ||\n");
    printf("|| 3.Quan ly trang thai     ||\n");
    printf("|| 4.Tim kiem vat tu        ||\n");
    printf("|| 5.Danh sach vat tu       ||\n");
    printf("|| 6.Sap xep vat tu         ||\n");
    printf("|| 0.Thoat                  ||\n");
    printf("==============================\n");
    printf("Chon: ");
}

int main() {
    sampleData();
	while (1) {
        menu();
        int choice = inputInt("", 1);
        
        switch (choice) {
            case 1:
                createMaterial();
                break;
            case 2:
                updateMaterial();
                break;
            case 3:
                manageMaterialStatus();
                break;
            case 4:
                searchMaterial();
                break;
            case 5:
                listMaterials();
                break;
            case 6:
                sortMaterials();
                break;
            case 7:
            	break;
            case 8:
                break;
            case 0:
                printf("\nTam biet!\n");
                return 0;
            default:
                printf("Chon sai!\n");
        }
    }
    return 0;
}

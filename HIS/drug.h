/*
 * 药品和药房管理模块
 */
#ifndef DRUG_H
#define DRUG_H

#include "structs.h"

/* ==============================================================================
 * 一、 底层文件读写与内存管理
 * ============================================================================== */
Drug *load_drugs_from_file();
void save_drugs_to_file(Drug *head);
void free_drugs(Drug *head);
Drug *find_drug_by_id(Drug *head, const char *id);
int generate_next_drug_id(Drug *head);

Pharmacy *load_pharmacies_from_file();
void save_pharmacies_to_file(Pharmacy *head);
void free_pharmacies(Pharmacy *head);
Pharmacy *find_pharmacy_by_id(Pharmacy *head, const char *id);
int generate_next_pharmacy_id(Pharmacy *head);

PharmacyDrug *load_pharmacy_drugs_from_file();
void save_pharmacy_drugs_to_file(PharmacyDrug *head);
void free_pharmacy_drugs(PharmacyDrug *head);

/* ==============================================================================
 * 二、 表格排版与计算支持函数
 * ============================================================================== */
void calc_drug_width(Drug *head, int *id_w, int *gn_w, int *tn_w, int *al_w, int *pr_w, int *st_w, int *dept_w);
void print_drug_line(int id_w, int gn_w, int tn_w, int al_w, int pr_w, int st_w, int dept_w);
void print_drug_header(int id_w, int gn_w, int tn_w, int al_w, int pr_w, int st_w, int dept_w);
void print_drug(Drug *d, int id_w, int gn_w, int tn_w, int al_w, int pr_w, int st_w, int dept_w);

void calc_pharmacy_width(Pharmacy *head, int *id_w, int *nm_w, int *loc_w);
void print_pharmacy_line(int id_w, int nm_w, int loc_w);
void print_pharmacy_header(int id_w, int nm_w, int loc_w);
void print_pharmacy(Pharmacy *p, int id_w, int nm_w, int loc_w);

int count_drugs(Drug *head);
Drug *get_nth_drug(Drug *head, int n);
int count_pharmacies(Pharmacy *head);
Pharmacy *get_nth_pharmacy(Pharmacy *head, int n);

/* ==============================================================================
 * 三、 核心业务交互逻辑 (CRUD)
 * ============================================================================== */
void add_drug();
void delete_drug();
void update_drug();
void query_drug();
void show_all_drugs();

void add_pharmacy();
void delete_pharmacy();
void query_pharmacy();
void show_all_pharmacies();

// 核心重构：处方发药与入库管理
void stock_in_pharmacy();          // 药房入库
void dispense_prescription_drug(); // 处方发药(带科室校验)
void show_pharmacy_drugs();        // 药房库存查询

#endif // DRUG_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include "Library.h"

int SLOTS;
library_t library;
int number_of_books;
int number_of_members;
int sum_rating;
int sum_books_ok;
int active_loans;



int get_event(char *str) {
    if(str==NULL || str[0]=='\0')return 0;
    if (strcmp(str, "#") == 0) return 1;
    if (strcmp(str, "S") == 0) return 2;
    if (strcmp(str, "G") == 0) return 3;
    if (strcmp(str, "BK") == 0) return 4;
    if (strcmp(str, "M") == 0) return 5;
    if (strcmp(str, "L") == 0) return 6;
    if (strcmp(str, "R") == 0) return 7;
    if (strcmp(str, "D") == 0) return 8;
    if (strcmp(str, "PG") == 0) return 9;
    if (strcmp(str, "PM") == 0) return 10;
    if (strcmp(str, "PD") == 0) return 11;
    if (strcmp(str, "F") == 0) return 12;
    if (strcmp(str, "TOP") == 0) return 13;
    if (strcmp(str, "AM") == 0) return 14;
    if (strcmp(str, "U") == 0) return 15;
    if (strcmp(str, "X") == 0) return 16;
    if (strcmp(str, "BF") == 0) return 17;
    return 0;  // default case
}



                                        //CHECK FUNCTIONS

//CHECK GENRE ID

int check_gid(int GID){

    genre_t *curr = library.genres;
    if(curr == NULL){
        return 0;
    }
    while(curr!=NULL){
        if(curr->gid == GID){
            return 1;
        }
        curr = curr->next;

    }
    return 0;
}

//CHECK BOOK ID

int check_bid(int GID , int BID){
    int gid_exist= check_gid(GID);
    if(gid_exist==0){
        return 0;
    }    
    
    genre_t *curr_genre = library.genres;
    while (curr_genre != NULL) {
        book_t *curr_book = curr_genre->books;
        while (curr_book != NULL) {
            if (curr_book->bid == BID) {
                return 0;
            }
            curr_book = curr_book->next;
        }
        curr_genre = curr_genre->next;
    }
    return 1;
            
        
}


//CHECK SID

int check_sid(int SID){
    member_t *curr_mem = library.members;
    if(curr_mem==NULL){
        return 0;
    }
    while(curr_mem!=NULL){
        if(curr_mem->sid==SID){
            return 1;
        }
        curr_mem=curr_mem->next;

    }
    return 0;
}


//AVL FUNCTIONS 


BookNode_t *find_in_avl(BookNode_t *root, char* title){
    //Anazhthsh sto dentro gia ton titlo
    if(root==NULL){
        return NULL;
    }
    int comparison=strcmp(title, root->title);

    if(comparison==0){
        return root;
    }
    if(comparison<0){
        return find_in_avl(root->lc, title);

    }else{
        return find_in_avl(root->rc , title);
    }
}


int node_height(BookNode_t *index){
    if(index==NULL){
        return 0;
    }else{
        return index->height;
    }

}

//Ypologismos megaliteroy paidioy
int get_max_index(int height_left , int height_right){
    if(height_left>height_right){
        return height_left;
    }else{
        return height_right;
    }
}


//Ypologismos isoropias tou dentrou
int get_balance(BookNode_t *index){
    if(index==NULL){
        return 0;
    }
    return node_height(index->lc)-node_height(index->rc);
}




BookNode_t *rotate_right(BookNode_t *unbalanced_index){
    //To ypodentro tou unbalanced_index
    BookNode_t *unbalanced_child=unbalanced_index->lc;
    BookNode_t *unbalanced_leaf= unbalanced_child->rc;

    //To rotation
    unbalanced_child->rc=unbalanced_index;
    unbalanced_index->lc=unbalanced_leaf;

    //Allagh toy height 
    unbalanced_index->height= 1 + get_max_index(node_height(unbalanced_index->lc), node_height(unbalanced_index->rc));
    unbalanced_child->height= 1 + get_max_index(node_height(unbalanced_child->lc), node_height(unbalanced_child->rc));

    return unbalanced_child; 
}


BookNode_t *rotate_left(BookNode_t *unbalanced_index){
    BookNode_t *unbalanced_child = unbalanced_index->rc;
    BookNode_t *unbalanced_leaf = unbalanced_child->lc;
    
    unbalanced_child->lc = unbalanced_index;
    unbalanced_index->rc = unbalanced_leaf;

    unbalanced_index->height= 1 + get_max_index(node_height(unbalanced_index->lc) , node_height(unbalanced_index->rc));
    unbalanced_child->height= 1 + get_max_index(node_height(unbalanced_child->lc) , node_height(unbalanced_child->rc));

    return unbalanced_child;
}



void free_bookindex(BookNode_t* root){
    if(root==NULL){
        return;
    }
    free_bookindex(root->lc);
    free_bookindex(root->rc);
    free(root);
}




                                        //CREATE FUNCTIONS

void printAVLTree(BookNode_t *root){
    // inorder print AVL tree
    if(root == NULL){
        return;
    }
    printAVLTree(root->lc);
    printf("%s (LC: %s | RC: %s) ->", root->title, root->lc->title, root->rc->title);
    printAVLTree(root->rc);
    printf("\n");
}

void printAllAVLTree(){
    genre_t *curr_genre = library.genres;
    while(curr_genre != NULL){
        printAVLTree(curr_genre->bookIndex);
        curr_genre = curr_genre->next;
    }
}


BookNode_t *insert_bookNode(BookNode_t *root, BookNode_t *new_node){
    if(root==NULL){
        new_node->lc=NULL;
        new_node->rc=NULL;
        new_node->height=1;
        return new_node;
    }

    //eisagwgh node sto dentro

    if(strcmp(new_node->title , root->title)<0){
        root->lc=insert_bookNode(root->lc , new_node);

    }else if(strcmp(new_node->title , root->title)>0){
        root->rc=insert_bookNode(root->rc , new_node);

    }else{

        free(new_node);
        return root;   
    }

    root->height= 1 + get_max_index(node_height(root->lc), node_height(root->rc));

        int tree_balance = get_balance(root);

        //Check gia rotations

        if(tree_balance > 1 && strcmp(new_node->title , root->lc->title)<0){
            return rotate_right(root);
        } 
        
        if(tree_balance < -1 && strcmp(new_node->title , root->rc->title)>0){
            return rotate_left(root);
        }

        if(tree_balance > 1 && strcmp(new_node->title , root->lc->title)>0){
            root->lc = rotate_left(root->lc);
            return rotate_right(root);
        }

        if(tree_balance < -1 && strcmp(new_node->title , root->rc->title)<0){
            root->rc = rotate_right(root->rc);
            return rotate_left(root);
        }
    return root;
}



BookNode_t* avl_delete_by_title(BookNode_t *root, const char *title, BookNode_t **removed_node) {
    if (!root) {
        *removed_node = NULL;
        return NULL;
    }

    int compare_result = strcmp(title, root->title);

    if (compare_result < 0)
        root->lc = avl_delete_by_title(root->lc, title, removed_node);
    else if (compare_result > 0)
        root->rc = avl_delete_by_title(root->rc, title, removed_node);
    else {

        *removed_node = root;


        if (!root->lc || !root->rc) {
            BookNode_t *curr_child;
            if(root->lc != NULL){
                curr_child=root->lc;
            }else{
                curr_child = root->rc;
            } 
            return curr_child;
        }

        BookNode_t *curr_child = root->rc;
        BookNode_t *curr_child_parent = root;
        while (curr_child->lc) {
            curr_child_parent = curr_child;
            curr_child = curr_child->lc;
        }

        strcpy(root->title, curr_child->title);
        root->book = curr_child->book;

        if (curr_child_parent->lc == curr_child)
            curr_child_parent->lc = curr_child->rc;
        else
            curr_child_parent->rc = curr_child->rc;

        *removed_node = curr_child;
    }

    if(root==NULL){
        return NULL;
    }

    

    root->height = 1 + get_max_index(node_height(root->lc), node_height(root->rc));
    int balance = get_balance(root);

    if (balance > 1) {
        if (get_balance(root->lc) >= 0)
            return rotate_right(root);
        else {
            root->lc = rotate_left(root->lc);
            return rotate_right(root);
        }
    }
    
    if (balance < -1) {
        if (get_balance(root->rc) <= 0)
            return rotate_left(root);
        else {
            root->rc = rotate_right(root->rc);
            return rotate_left(root);
        }
    }

    return root;
}








int compare_Books(book_t* book_a, book_t* book_b) {
    if (book_a->avg > book_b->avg){
        return 1;
    } 
    if (book_a->avg < book_b->avg){ 
        return -1;
    }
    if (book_a->bid < book_b->bid){ 
        return 1;
    }
    if (book_a->bid > book_b->bid){ 
        return -1;
    }
    return 0;
}




void heapifyUp(RecHeap_t* h, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (compare_Books(h->heap[index], h->heap[parent]) > 0) {

            book_t* book = h->heap[index];
            h->heap[index] = h->heap[parent];
            h->heap[parent] = book;

            //Kanei swap 
            h->heap[index]->heap_pos=index;
            h->heap[parent]->heap_pos=parent;

            index = parent;


        } else {
            break;
        }
    }
}


void heapifyDown(RecHeap_t* h , int index){
    while(1){
        int left = 2 * index + 1;
        int right = 2* index + 2;
        int largest = index;

        if(left < h->size && compare_Books(h->heap[left], h->heap[largest])> 0){
            largest = left;
        }
        if(right < h->size && compare_Books(h->heap[right] , h->heap[largest])>0){
            largest = right;
        }

        if(largest!=index){

            book_t * book = h->heap[index];
            h->heap[index] = h->heap[largest];
            h->heap[largest] = book;

            //kanei swap
            h->heap[index]->heap_pos=index;
            h->heap[largest]->heap_pos=largest;

            index = largest;
        }else{
            break;
        }
    }
}




void insert_recommendation_heap(book_t *book){

    RecHeap_t *h =library.recommendations;
    if (h->size == CAPACITY){
        int min=0;
        for(int i=1; i < h->size; i++){
            if(compare_Books(h->heap[i], h->heap[min]) < 0){
                min=i;
            }
            
        }
        if(compare_Books(book , h->heap[min]) > 0){
            h->heap[min]->heap_pos = -1;
            h->heap[min]= book;
            book->heap_pos = min;

            int parent = (min-1)/2;

            if(min>0 && compare_Books(book , h->heap[parent]) > 0){
                
                heapifyUp(h,min);
            }else{

                heapifyDown(h,min);
            }
            
        }
        return;

    }

    
    // prsosthikh neou vivliou sto heap
    h->heap[h->size] = book;
    int index = h->size;
    book->heap_pos = index;
    h->size++;

    //kanei jana max_heap
    heapifyUp(h, index);
}







void update_heap(book_t* book){
    if(book->heap_pos==-1){
        insert_recommendation_heap(book);
        return;
    }

    RecHeap_t * heap=library.recommendations;
    int position=book->heap_pos;
    int parent=(position-1)/2;
    if(parent>=0 && compare_Books(book, heap->heap[parent]) > 0){
        heapifyUp(heap , position);
    }else{
        //vrisko ta paidia
        int left = 2* position + 1;
        int right = 2* position +2;
        int largest =position;
        if(left < heap->size && compare_Books(heap->heap[left], heap->heap[largest])>0){
            heapifyDown(heap , position);
        }
        else if(right < heap->size && compare_Books(heap->heap[right], heap->heap[largest])>0){
            heapifyDown(heap , position);
        } 
        
    }        
      
}


void print_recommendation_heap(){
    RecHeap_t *h = library.recommendations;
    printf("Recommendation Heap (size = %d):\n", h->size);

    if (h->size == 0) {
        printf("[empty]\n");
        return;
    }

    for (int i = 0; i < h->size; i++) {
        if (h->heap[i] != NULL) {
            printf("  %d: %s (BID=%d, GID=%d, avg=%d)\n",
                   i,
                   h->heap[i]->title,
                   h->heap[i]->bid,
                   h->heap[i]->gid,
                   h->heap[i]->avg);
        } else {
            printf("  %d: NULL\n", i);
        }
    }
}

void heap_initialize() {

    library.recommendations = (RecHeap_t*) malloc(sizeof(RecHeap_t));
    library.recommendations->size = 0;
    library.recommendations->capacity = CAPACITY;

    for (int i = 0; i < CAPACITY; i++) {
        library.recommendations->heap[i] = NULL;
    }
    //printf("malloc okkkkkkkkk!\n");
}


void create_book(int BID , int GID , char TITLE[TITLE_MAX]){
    book_t *new_book = (book_t*)malloc(sizeof(book_t));
    BookNode_t *new_index= (BookNode_t*)malloc(sizeof(BookNode_t));

    new_book->bid = BID; 
    new_book->gid = GID;
    strcpy(new_book->title, TITLE);
    new_book->sum_scores = 0;
    new_book->n_reviews = 0;
    new_book->avg=0;
    new_book->lost_flag=0;
    new_book->next = NULL;
    new_book->prev = NULL;
    new_book->heap_pos=-1;

    //arxikopoihsh ton pedion book_index
    strcpy(new_index->title , TITLE);
    new_index->book=new_book; 
    new_index->lc=NULL;
    new_index->rc=NULL;
    new_index->height=1;

    genre_t *curr_genre = library.genres;

    while(curr_genre!=NULL && curr_genre->gid != GID){
        curr_genre=curr_genre->next;
    }

    if(curr_genre->books==NULL){
        new_book->next=NULL;
        new_book->prev=NULL;
        curr_genre->books = new_book;

        //eisagogh sto AVL 
        curr_genre->bookIndex = insert_bookNode(curr_genre->bookIndex, new_index);

        //eisagogh sto heap
        insert_recommendation_heap(new_book);

    }else{
        book_t *curr_book = curr_genre->books;
        while(curr_book->next!=NULL){
            curr_book=curr_book->next;
        }
        curr_book->next=new_book;
        new_book->prev=curr_book;
        new_book->next=NULL;
        curr_genre->bookIndex = insert_bookNode(curr_genre->bookIndex, new_index);
        insert_recommendation_heap(new_book);
    }
    //printAllAVLTree();
    number_of_books+=1;
    

}



//CREATE GENRE

void create_genre(int gid, char genre_name[NAME_MAX]){

    // desmeuo xoro sti mnimi gia mia katigoria
    genre_t *new_genre = (genre_t*)malloc(sizeof(genre_t));
    // arxikopoiisa ta pedia pou gnorizo
    new_genre->gid = gid;
    strcpy(new_genre->name, genre_name);
    new_genre->next = NULL;
    new_genre->books = NULL;
    new_genre->slots=0;
    new_genre->lost_count=0;
    new_genre->invalid_count=0;
    new_genre->bookIndex=NULL;
    new_genre->display=NULL;
    new_genre->points=0;
    new_genre->rem=0.0;

    // eisagogi sti lista genres tis library
    if(library.genres == NULL){
        library.genres = new_genre;
        return;
    }else{
        // diatrexo ti lista kai kano tin eisagogi ekei pou prepei sorted by gid
        genre_t *curr = library.genres;
        genre_t *prev = curr;
        while(curr != NULL){
            if(curr->gid < gid){
                prev = curr;
                curr = curr->next;
            }else{
                // VALTE ELEGXO AN PREPEI NA MPEI STIN ARXI TIS LISTAS
                if(library.genres->gid > gid){
                    new_genre->next = library.genres;
                    library.genres = new_genre;
                    return;
                }
                new_genre->next =curr;
                prev->next = new_genre;
                return;
            }
        }
        // eisagogi sto telos tis listas
        prev->next = new_genre;
    }
}



void print_activity(){
    printf("-------- MemberActivity list :  --------\n");
    MemberActivity_t *curr= library.activity;
    while(curr!=NULL){
        printf("%d %d %d %d\n" , curr->sid , curr->loans_count , curr->reviews_count , curr->scores_sum);
        curr=curr->next;
    }

}

MemberActivity_t* create_ActivityNode(int SID){
    MemberActivity_t *new_activity = (MemberActivity_t*)malloc(sizeof(MemberActivity_t));
    new_activity->sid=SID;
    new_activity->loans_count=0;
    new_activity->reviews_count=0;
    new_activity->scores_sum=0;
    new_activity->next=NULL;

    MemberActivity_t* curr = library.activity;
    if(curr==NULL){
        library.activity=new_activity;
    }else{
        new_activity->next=curr;
        library.activity=new_activity;
    }
    
    // print_activity();
    return new_activity;
}




void create_member(int SID , char NAME[NAME_MAX]){
    member_t *new_member = (member_t*)malloc(sizeof(member_t));
    new_member->sid=SID;
    strcpy(new_member->name , NAME);
    new_member->next=NULL;
    loan_t *sentinel= (loan_t*)malloc(sizeof(loan_t));
    sentinel->bid=0;
    sentinel->sid=0;
    sentinel->next=NULL;
    loan_t *loan=sentinel;
    new_member->loans=loan;
    new_member->activity=NULL;



    if(library.members == NULL){
        library.members = new_member;
        new_member->activity=create_ActivityNode(SID);
        number_of_members+=1;

        return;
    }else{
        // diatrexo ti lista kai kano tin eisagogi ekei pou prepei sorted by sid
        member_t *curr = library.members;
        member_t *prev = curr;
        while(curr != NULL){
            if(curr->sid < SID){
                prev = curr;
                curr = curr->next;

            }else{
                if(curr->sid > SID){
                    new_member->next = library.members;
                    library.members = new_member;
                    new_member->activity=create_ActivityNode(SID);
                    number_of_members+=1;

                    return;
                }
                new_member->next =curr;
                prev->next = new_member;
                new_member->activity=create_ActivityNode(SID);
                number_of_members+=1;

                return;
            }
        }
        // eisagogi sto telos tis listas
        prev->next = new_member;
        new_member->activity = create_ActivityNode(SID);
        number_of_members+=1;
        return;
    }
    


}


int create_loan(int BID , int SID){
    loan_t *new_loan=(loan_t*)malloc(sizeof(loan_t));
    new_loan->sid=SID;
    new_loan->bid=BID;
    new_loan->next=NULL;
    member_t *curr = library.members;

    while(curr!=NULL){
        if(curr->sid==SID){
            
            break;
        }
        curr=curr->next;
    }

    if(curr==NULL) return 0;

    curr->activity->loans_count++;
    loan_t *sentinel_node = curr->loans->next;
    loan_t *curr_loan = curr->loans->next;
    if(curr_loan==NULL){
        curr->loans->next=new_loan;
    }else{
        loan_t *prev = curr->loans;
        while (curr_loan!=NULL){
            if(curr_loan->bid==BID){
                return 0;
            }
            prev= curr_loan;
            curr_loan=curr_loan->next;
        }
        new_loan->next =sentinel_node->next;
        sentinel_node->next=new_loan;
    }
    active_loans++;
    return 1;
}


genre_t *find_genre_by_gid(int gid) {
    genre_t *curr = library.genres;
    while (curr != NULL) {
        if (curr->gid == gid) {
            return curr;          
        }
        curr = curr->next;
    }
    return NULL;                  

}



book_t* find_book(int BID){
    genre_t *curr_genre = library.genres;
    while (curr_genre !=NULL){
        book_t *curr_book = curr_genre->books;
        while (curr_book !=NULL){
            if (curr_book->bid == BID){
                return curr_book;
            }
            curr_book = curr_book->next;
        }
        curr_genre = curr_genre->next;

    }

}


void lost_book(int BID , char* STATUS){
    book_t *curr_book=find_book(BID);
    //printf("%d\n", curr_book->bid);
    if(curr_book == NULL || curr_book->heap_pos==-1){
        return;
    }

    genre_t *genre = find_genre_by_gid(curr_book->gid);
    if(genre!=NULL){
        genre->lost_count++;
    }

    curr_book->lost_flag=1;
    RecHeap_t *h = library.recommendations;
    int posistion=curr_book->heap_pos;

    if(posistion==h->size-1){

        h->heap[posistion]=NULL;

    }else{

        book_t *temp_book= h->heap[posistion];
        h->heap[posistion] = h->heap[h->size-1];
        h->heap[h->size-1] = temp_book;

        if(h->heap[posistion]!=NULL){
            h->heap[posistion]->heap_pos = posistion;
        }

        if(posistion>0){
            int parent = (posistion-1)/2;
            if(compare_Books(h->heap[posistion], h->heap[parent]) > 0){
                heapifyUp(h, posistion);
            }else{
                heapifyDown(h, posistion);
            }

        }else{
            heapifyDown(h, posistion);
        }    
        
    }
    curr_book->heap_pos=-1;
    h->size--;

    if (h->size < CAPACITY) {
        genre_t *curr_genre = library.genres;
        book_t *best_candidate = NULL;
        
        while(curr_genre != NULL) {
            book_t *curr_book_list = curr_genre->books;
            while(curr_book_list != NULL) {
                if(curr_book_list->lost_flag == 0 && 
                   curr_book_list->heap_pos == -1 && 
                   curr_book_list->n_reviews > 0) {
                    
                    if(best_candidate == NULL || 
                       compare_Books(curr_book_list, best_candidate) > 0) {
                        best_candidate = curr_book_list;
                    }
                }
                curr_book_list = curr_book_list->next;
            }
            curr_genre = curr_genre->next;
        }
        
        if(best_candidate != NULL) {
            insert_recommendation_heap(best_candidate);
        }
    }
}




void delete_loan(int SID , int BID){
    member_t *curr_member= library.members;
    while(curr_member!=NULL){
        if(curr_member->sid==SID){
            break;
        }
        curr_member=curr_member->next;
    }
    loan_t *curr_loan=curr_member->loans->next;
    loan_t *prev_loan=curr_member->loans;
    while(curr_loan!=NULL){
        if(curr_loan->bid==BID){
            break;
        }
        prev_loan=curr_loan;
        curr_loan=curr_loan->next;
    }
    prev_loan->next=curr_loan->next;
    active_loans--;

    free(curr_loan);
    


}




void reorder_book(int BID){
    book_t *book = find_book(BID);
    int GID=book->gid;
    genre_t *correct_gerne=library.genres;
    while(correct_gerne!=NULL){
        if(correct_gerne->gid==GID){
            break;
        }
        correct_gerne=correct_gerne->next;
    }
    if(book->prev!=NULL){ 
        book->prev->next=book->next;
    }

    if(book->next!=NULL){ 
        book->next->prev= book->prev;
    }    

    if(correct_gerne->books==book){
        correct_gerne->books = book->next;
    }    
    
    book->prev =book->next = NULL;


    book_t *current_book = correct_gerne->books;
    book_t *prev_book = NULL;
    while(current_book!=NULL){
        if(book->avg > current_book->avg){
            break;
        }
        else if(book->avg==current_book->avg){
            if(book->bid < current_book->bid){
                break;
            }
            
        }
        prev_book=current_book;
        current_book=current_book->next;

    }
    book->next=current_book;
    book->prev=prev_book;
    if(current_book!=NULL){ 
        current_book->prev = book;
    }

    if(prev_book!=NULL){ 
        prev_book->next=book; 

    }else {
        correct_gerne->books = book;
    }  
    
    book_t *curr_for_print=correct_gerne->books;
    while(curr_for_print!=NULL){
        curr_for_print=curr_for_print->next;
    }
    
}









void print_member(){

    member_t *curr = library.members;
    if(curr == NULL){
        printf("List of members is empty!\n");
    }else{
        while(curr != NULL){
            printf("Member: %d %s %d\n" , curr->sid, curr->name, curr->activity->sid);
            curr = curr->next;
        }
    }
    
}



void print_genre(){

    genre_t *curr = library.genres;
    if(curr == NULL){
        printf("List of genres is empty!\n");
    }else{
        while(curr != NULL){
            printf(" Genre : <%d> <%s>\n", curr->gid, curr->name);
            curr = curr->next;
        }
    }
    
}



int genre_points(int GID){
    genre_t *curr_genre=library.genres;
    int sum_score=0;
    while(curr_genre!=NULL){
        
        if(curr_genre->gid==GID){
            
            book_t *curr_book=curr_genre->books;
            while(curr_book!=NULL){
                if(curr_book->n_reviews>0 && curr_book->lost_flag==0){
                    sum_score+=curr_book->sum_scores;
                }else if(curr_book->lost_flag==1){
                    curr_genre->lost_count+=1;
                }

                curr_book=curr_book->next;
            }
        }    
        curr_genre=curr_genre->next;
    }
    return sum_score;
}

int total_points(){
    genre_t *curr_genre = library.genres;
    int total_points=0;    
    while(curr_genre!=NULL){               
        curr_genre->points = genre_points(curr_genre->gid);
        total_points+=curr_genre->points;
        curr_genre=curr_genre->next;
    }
    
    return total_points;
}








void rem_slots(){
    genre_t *curr_genre = library.genres;
    double max_rem=0;
    int max_gid=0;
    int found=0;
    while(curr_genre!=NULL){
        if(curr_genre->rem>max_rem){
            max_rem=curr_genre->rem;
            max_gid=curr_genre->gid;

        }else if (curr_genre->rem==max_rem){
            if(curr_genre->gid < max_gid){
                max_gid=curr_genre->gid;
            }
        }
        curr_genre=curr_genre->next; 
    }

    curr_genre=library.genres;
    while(curr_genre!=NULL){
        if(curr_genre->gid==max_gid){
            curr_genre->slots++;
            curr_genre->rem=0.0;
        }
        curr_genre=curr_genre->next;
    }
      
}


void fill_display(){
    genre_t *curr_genre = library.genres;
    while (curr_genre != NULL) {
        if (curr_genre->display != NULL) {
            free(curr_genre->display);
            curr_genre->display = NULL;
        }
        curr_genre = curr_genre->next;
    }
    curr_genre = library.genres;
    while(curr_genre!=NULL){
        if(curr_genre->slots <= 0){
            curr_genre = curr_genre->next;
            continue;
        }
        curr_genre->display = malloc(curr_genre->slots * sizeof(book_t*));
        book_t *curr_book = curr_genre->books;
        int i=0;
        for(int i=0; i<curr_genre->slots; i++){
            curr_genre->display[i]=NULL;
        }
    
        while(i < curr_genre->slots && curr_book != NULL){
            if(curr_book->lost_flag==0){
                curr_genre->display[i] = curr_book;
                i++;
            }
            
            curr_book = curr_book->next;
            
        }
        curr_genre=curr_genre->next;
    }    
}
    
    


int main(int argc, char **argv) {
    heap_initialize();
    FILE* fptr;
    char line[256], *split_line, parameter, genre_name[NAME_MAX], title[TITLE_MAX], extra , name[NAME_MAX] ,score[32] ,status[32];
    int exist = 0, gid, bid , sid, score_to_int ,total_score, D_happend=0;
    fptr = fopen(argv[1], "r");
    if (fptr == NULL) {
        printf("The file is not opened.");
        return 0;
    }


    if (argc != 2) {
		fprintf(stderr, "Usage: %s <input_file>\n",argv[0]);
        fclose(fptr);
		exit(EXIT_FAILURE);
    }	

    while (fgets(line, sizeof(line), fptr)) {
        split_line = line;
        while (split_line && isspace(*split_line))
			split_line++;
		if (!split_line || *split_line=='\0'){
			continue;}
		char token[8];
		if (sscanf(split_line, "%7s", token) != 1) {
			fprintf(stderr, "Could not parse event type out of input line:\n\t%s",split_line);
		
            
		}


		switch (get_event(token)) {
            case 0:
                break;
			case 1:
				break;
			case 2:
                if (sscanf(split_line, "S %d %c", &SLOTS , &extra) != 1) {
                    fprintf(stderr, "Event S parsing error\n");
                    fclose(fptr);
                    exit(EXIT_FAILURE);

                }
                printf("DONE!\n");
				break;
			case 3:
                if (sscanf(split_line, "G %d \"%[^\"]\" %c", &gid, &genre_name, &extra) != 2) {
                    fprintf(stderr, "Event G parsing error\n");
                    break;
                }
                exist = check_gid(gid);
                if(exist == 0){
                    // i katigoria den uparxei ara tha tin prostheso
                    create_genre(gid, genre_name);
                    printf("DONE!\n");
                    //print_genre();
                }else  if(exist == 1){
                    // i katigoria uparxei idi ara den tin prostheto
                    fprintf(stderr, "IGNORED!\n");
                }
				break;
            case 4:
                if(sscanf(split_line, "BK %d %d \"%[^\"]\" %c", &bid , &gid , &title , &extra )!=3){
                    fprintf(stderr, "Event BK parsing error\n");
                    break;
                }

                exist=check_bid(gid , bid);
                if(exist==0){
                    
                    fprintf(stderr, "IGNORED!\n");

                }else{

                    create_book(bid , gid , title);
                    printf("DONE!\n");
                }
                break;
            
            case 5:
                if(sscanf(split_line, "M %d %s %s" , &sid , &name ,&extra)!=2){
                    fprintf(stderr, "Event M parsing error\n");
                    break;
                }else{
                    int sid_exist=check_sid(sid);
                    if(sid_exist==1){
                        printf("IGNORED!\n");
                    }else{
                        create_member(sid , name);
                        
                        printf("DONE!\n");
                        //print_member();
                    }
                }
                break;
			
            case 6:
                if(sscanf(split_line, "L %d %d %s" , &sid , &bid , &extra)!=2){
                    fprintf(stderr , "Event L parsing error\n");
                    break;
                }else{
                    int exist_bid = 0;
                    int exist_sid=(check_sid(sid));
                    genre_t *curr_genre = library.genres;
                    while (curr_genre != NULL) {
                        book_t *curr_book = curr_genre->books;
                        while (curr_book != NULL) {
                            if (curr_book->bid == bid) {
                                exist_bid=1;
                            }
                            curr_book = curr_book->next;
                        }
                    
                        curr_genre = curr_genre->next;
                    }
                    if(exist_bid==1 && exist_sid==1){
                        int not_loaned = create_loan(bid , sid);
                        // print_activity();
                        if(not_loaned==1){
                            printf("DONE!\n");
                        }else{
                            printf("IGNORED!\n");
                        }    
                    }else{
                        printf("IGNORED!\n");
                    }    

                }
                break;
            case 7:
                
                if(sscanf(split_line, "R %d %d %s %s %s" , &sid , &bid , score , status , &extra)!=4){
                    fprintf(stderr , "Event R parsing error\n");
                    break;

                }else{
                    member_t *curr_memeber= library.members;
                    while(curr_memeber!=NULL){
                        if(curr_memeber->sid==sid){
                            break;
                        }
                        curr_memeber=curr_memeber->next;
                    }
                    if(curr_memeber!=NULL){

                        loan_t *curr_loan=curr_memeber->loans->next;
                        while(curr_loan!=NULL){
                            if(curr_loan->bid== bid){
                                break;
                            }
                            curr_loan=curr_loan->next;
                        }

                        if(curr_loan!=NULL){
                        
                            //printf("%s\n", status);
                            if(strcmp(status, "lost" )==0){
                                lost_book(bid ,status);

                                delete_loan(sid, bid);
                                printf("DONE!\n");


                                
                            }else if (strcmp(status , "ok")==0){
                                if(strcmp(score,"NA")!=0){
                                    score_to_int=atoi(score);
                                    if(score_to_int>=0 && score_to_int<=10){
                                        sum_rating+=score_to_int;
                                        sum_books_ok+=1;
                                        book_t *rewrite_book = find_book(bid);

                                        int old_avg=rewrite_book->avg;

                                        rewrite_book->n_reviews+=1;
                                        rewrite_book->sum_scores+=score_to_int;
                                        curr_memeber->activity->scores_sum+=score_to_int;
                                        curr_memeber->activity->reviews_count+=1;
                                        rewrite_book->avg=floor(rewrite_book->sum_scores/rewrite_book->n_reviews);                                        
                                        if(rewrite_book->avg!=old_avg){
                                            update_heap(rewrite_book);
                                        }
    
                                        
                                        reorder_book(bid);
                                        delete_loan(sid,bid);
                                        printf("DONE!\n");

                                    }else{
                                        printf("IGNORED!\n");
                                    }      
                                }else{
                                    delete_loan(sid,bid);
                                    printf("DONE!\n");
                                    
                                }
                                

                            }
                        }else{
                            printf("IGNORED!\n");

                        }
                    
                    }else{
                        printf("IGNORED!\n");
                        break;
                    } 
                    
                
                }
                // print_activity();
                break;
            
            case 8:
                
                if(sscanf(split_line, "D %c" , &extra)==1){
                    fprintf(stderr , "Event D parsing error\n");
                    break;
                }else{
                    D_happend=1;
                    total_score=total_points();
                    if(total_score==0){
                        genre_t *curr_genre=library.genres;
                    }
                    int remain_slots=SLOTS;
                    genre_t *curr_genre=library.genres;

                    while(curr_genre!=NULL){
                        if(curr_genre->points!=0 && total_score!=0){
                            curr_genre->slots=floor((double)curr_genre->points/total_score*SLOTS);
                            curr_genre->rem=((double)curr_genre->points/total_score*SLOTS)-curr_genre->slots;
                            remain_slots=remain_slots-curr_genre->slots;
                        }else{
                            curr_genre->slots=0;
                            curr_genre->rem=0;
                        }    
                        curr_genre=curr_genre->next;

                            
                    }
                    while(remain_slots>0){
                        rem_slots();
                        remain_slots--;
                    }    
                    curr_genre=library.genres;

                     while(curr_genre!=NULL){
                         curr_genre=curr_genre->next;
                    }
                    fill_display();
                    break;  
                } 
                
                
            case 9:
                if(sscanf(split_line, "PG %d %c", &gid, &extra )!=1){
                    fprintf(stderr, "Event PG parsing error\n");
                    break;
                }else{
                    int exist=check_gid(gid);
                    if(exist==0){
                        printf("IGNORED!\n");

                    }else{
                        genre_t *curr_genre = library.genres;
                        while(curr_genre!=NULL){
                            if(curr_genre->gid==gid){
                                break;
                                
                            }
                            curr_genre=curr_genre->next;
                        }
                        book_t *curr_book=curr_genre->books;
                        while(curr_book!=NULL){
                            printf("<%d> <%d>\n",curr_book->bid , curr_book->avg);
                            curr_book=curr_book->next;
                            
                        }
                    }
                    break;
                }



            case 10:
                if(sscanf(split_line, "PM %d %c", &sid, &extra )!=1){
                    fprintf(stderr, "Event PM parsing error\n");
                    break;
                }else{
                    printf("LOANS:\n");
                    int exist=check_sid(sid);
                    if(exist==1){
                        member_t *curr_member=library.members;
                        while(curr_member!=NULL){
                            if(curr_member->sid==sid){
                                break;
                            }
                            curr_member=curr_member->next;
                        }
                        if(curr_member->loans!=NULL){
                            loan_t *curr_loan = curr_member->loans->next; //LOGO SENTINEL
                            while(curr_loan!=NULL){
                                printf("<%d>\n",curr_loan->bid);
                                curr_loan=curr_loan->next;
                            }
                        }
                        
                    }
                    break;

                }
            case 11:
                if(sscanf(split_line, "PD %c", &extra )==1){
                    fprintf(stderr, "Event PD parsing error\n");
                    break;
                }
                else{
                    printf("DISPLAY:\n");
                    if(D_happend!=0 && SLOTS!=0 && total_score!=0){
                        genre_t *curr_genre = library.genres;

                        while(curr_genre!=NULL){
                            printf("<%d>\n", curr_genre->gid);

                            for(int i=0; i<curr_genre->slots; i++){
                                if(curr_genre->display[i]!=NULL){
                                    printf("<%d> , <%d>\n", curr_genre->display[i]->bid, curr_genre->display[i]->avg);
                                }
                            }
                            curr_genre=curr_genre->next;
                        }     
                    }else{
                        printf("(empty)\n");
                    }
                    break;
                }

            case 12:
                int found=0;
                if(sscanf(split_line, "F \"%[^\"]\" %c", &title , &extra )!=1){
                    fprintf(stderr, "Event F parsing error\n");
                    break;
                }else{
                    genre_t *curr_genre = library.genres;
                    while(curr_genre!=NULL){
                        BookNode_t *curr_index=find_in_avl(curr_genre->bookIndex, title);
                        if(curr_index!=NULL){
                            book_t *curr_book = curr_index->book;
                            printf("Book %d \"%s\" ", curr_book->bid , curr_book->title);
                            found=1;
                            
                            if(curr_book->n_reviews==0){
                                printf("avg=NA\n");

                            }else{
                                printf("avg=%.1f\n", (double)curr_book->sum_scores/curr_book->n_reviews);
                            }
                        }
                        curr_genre=curr_genre->next;
                    }
                    if(found==0){
                        printf("NOT FOUND\n");
                    }

                    break;
                }

            case 13:
                int num;
                if(sscanf(split_line, "TOP %d %c", &num, &extra )!=1){
                    fprintf(stderr, "Event TOP parsing error\n");
                    break;
                }
                else{
                    RecHeap_t* heap = library.recommendations;
                    printf("Top Books:\n");
                    if(heap->size == 0){
                        printf("(empty)\n");
                        break;
                    }

                    RecHeap_t copy_heap;
                    copy_heap.size= heap->size;
                    copy_heap.capacity=heap->capacity;

                    for(int i=0; i<heap->size; i++){
                        copy_heap.heap[i]=heap->heap[i];
                    }

                    for(int i =(copy_heap.size-2)/2; i>=0; i--){
                        heapifyDown(&copy_heap, i);
                    }

                    int limit;
                    if(num<copy_heap.size){
                        limit=num;
                    }else{
                        limit=copy_heap.size;
                    }

                    for(int i=0; i<limit; i++){
                        book_t *best_book = copy_heap.heap[0];
                        printf("%d \"%s\" avg = %d\n", best_book->bid, best_book->title , best_book->avg);
                        if(i< limit-1){    
                            copy_heap.heap[0]=copy_heap.heap[copy_heap.size-1];
                            copy_heap.size--;
                            if(copy_heap.size > 0){
                                heapifyDown(&copy_heap, 0);
                            }

                        }
                    }                    
                    //print_recommendation_heap();
                    break;
                }
                



            case 14:
                if(sscanf(split_line, "AM %c", &extra )==1){
                    fprintf(stderr, "Event AM parsing error\n");
                    break;
                }
                else{
                    if(library.activity==NULL){
                        printf("IGNORED!");
                        break;
                    }
                    int max_score=0; 

                    MemberActivity_t *curr_activity=library.activity;

                    while(curr_activity!=NULL){
                        int score= curr_activity->loans_count + curr_activity->reviews_count;
                        if(score>max_score){
                            max_score=score;
                        }
                        curr_activity=curr_activity->next;
                    }
                    if(max_score==0){
                        printf("No Members Found\n");
                        break;
                    }
                    printf("Active Members:\n");

                    curr_activity=library.activity;
                    while(curr_activity!=NULL){
                        if(curr_activity->loans_count + curr_activity->reviews_count==max_score){
                            member_t *curr_member= library.members;
                            while(curr_member!=NULL){
                                if(curr_member->sid==curr_activity->sid){
                                    printf("%d %s loans = %d reviews = %d\n", curr_activity->sid , curr_member->name , curr_activity->loans_count , curr_activity->reviews_count);
                                }
                                curr_member=curr_member->next;
                            }
                        }    
                        curr_activity=curr_activity->next;
                    }
                    
                }    
                break;


            case 15:
                int bid;
                char new_title[TITLE_MAX];
                if(sscanf(split_line, "U %d \"%[^\"]\" %c", &bid , new_title , &extra )!=2){
                    fprintf(stderr, "Event U parsing error\n");
                    break;
                }else{
                    
                    book_t *book = find_book(bid);
                    //printf("book title:%s  book id:%d", book->title , book->bid);
                    if(book==NULL || book->lost_flag==1){
                        printf("IGNORED!\n");
                        break;
                    }
                    genre_t *genre = find_genre_by_gid(book->gid);
                    if(genre==NULL || genre->bookIndex==NULL){
                        printf("IGNORED!\n");
                        break;
                    }

                    char old_title[TITLE_MAX];
                    strcpy(old_title, book->title);


                    BookNode_t *node = NULL;
                    genre->bookIndex = avl_delete_by_title(genre->bookIndex, old_title , &node);

                    if(node==NULL){
                        printf("IGNORED!\n");
                        break;
                    }

                    strcpy(book->title , new_title);
                    strcpy(node->title , new_title);

                    genre->bookIndex = insert_bookNode(genre->bookIndex, node);

                    printf("DONE\n");
                    // printAllAVLTree();
                    break;
                }

            case 16: 
                if(sscanf(split_line, "X %c", &extra )==1){
                    fprintf(stderr, "Event X parsing error\n");
                    break;
                }else{
                    
            
                    double avg_ratings= (double)sum_rating/sum_books_ok;

                    printf("Number of Members:%d\n" , number_of_members);
                    printf("Number of books:%d\n" , number_of_books);
                    printf("Number of Active Loans: %d\n", active_loans);
                    printf("Average Ratings: %.2f\n" , avg_ratings);

                    break;
                    

                }

             
            case 17:
                
                if(sscanf(split_line, "BF %c", &extra )==1){
                    fprintf(stderr, "Event BF parsing error\n");
                    break;
                }
                else{

                    genre_t *curr_genre= library.genres;
                    while(curr_genre!=NULL){

                        //Free bookindex AVL
                        free_bookindex(curr_genre->bookIndex);

                        //Free books gia kathe genre
                        book_t *curr_book= curr_genre->books;
                        while(curr_book!=NULL){
                            book_t *next_book = curr_book->next;
                            free(curr_book);
                            curr_book=next_book;
                        }

                        //Free Display
                        if(curr_genre->display!=NULL){
                            free(curr_genre->display);
                        }

                        //Free Genre
                        genre_t *next_genre= curr_genre->next;
                        free(curr_genre);
                        curr_genre=next_genre;
                    }
                    library.genres=NULL;


                    //Free member
                    member_t *curr_member = library.members;
                    while(curr_member!=NULL){
                        //Free loans
                        loan_t *curr_loan=curr_member->loans;
                        while(curr_loan!=NULL){
                            loan_t *next_loan=curr_loan->next;
                            free(curr_loan);
                            curr_loan=next_loan;

                        }

                        member_t *next_member=curr_member->next;
                        free(curr_member);
                        curr_member=next_member;
                    }
                    library.members=NULL;

                    //Free Member Acitivity
                    MemberActivity_t *curr_activity = library.activity;
                    while(curr_activity!=NULL){
                        MemberActivity_t *next_activity = curr_activity->next;
                        free(curr_activity);
                        curr_activity=next_activity;
                    } 
                    library.activity=NULL;

                    //Free heap
                    if(library.recommendations != NULL){
                        free(library.recommendations);
                        library.recommendations = NULL;
                    }

                    printf("DONE!\n");
                    break;


                }

			default:
				fprintf(stderr, "WARNING: Unrecognized event %c. Continuing...\n",parameter);
				break;
		}
    }
    fclose(fptr);
    return 0;
}
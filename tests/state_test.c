//////////////////////////////////////////////////////////////////
//
// Test για το state.h module
//
//////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <math.h>
#include "acutest.h"			// Απλή βιβλιοθήκη για unit testing

#include "state.h"
#include "vec2.h"


///// Βοηθητικές συναρτήσεις ////////////////////////////////////////
//
// Ελέγχει την (προσεγγιστική) ισότητα δύο double
// (λόγω λαθών το a == b δεν είναι ακριβές όταν συγκρίνουμε double).
static bool double_equal(double a, double b) {
	return fabs(a-b) < 1e-6;
}

// Ελέγχει την ισότητα δύο διανυσμάτων
static bool vec2_equal(Vector2 a, Vector2 b) {
	return double_equal(a.x, b.x) && double_equal(a.y, b.y);
}
/////////////////////////////////////////////////////////////////////


void test_state_create() {

	State state = state_create();
	TEST_ASSERT(state != NULL);

	StateInfo info = state_info(state);
	TEST_ASSERT(info != NULL);

	TEST_ASSERT(!info->paused);
	TEST_ASSERT(info->score == 0);

	// Προσθέστε επιπλέον ελέγχους
	Vector2 top_left1 = {-1000000, -1000000};
	Vector2 bottom_right1 = {100000000, 100000000};

	Vector2 top_left2 = {-3000000, -3000000};
	Vector2 bottom_right2 = {300000000, 300000000};

	List objects1 = state_objects(state, top_left1, bottom_right1);
	List objects2 = state_objects(state, top_left2, bottom_right2);

	int asteroid_num1 = 0;
	for(ListNode node = list_first(objects1);
	    node != LIST_EOF;
		node = list_next(objects1, node)){

		Object obj = list_node_value(objects1, node);
		if(obj->type == ASTEROID){
			asteroid_num1++;
			TEST_ASSERT(obj->size >= ASTEROID_MIN_SIZE && obj->size <= ASTEROID_MAX_SIZE);
		}	
	}

	int asteroid_num2 = 0;
	for(ListNode node = list_first(objects2);
	    node != LIST_EOF;
		node = list_next(objects2, node)){

		Object obj = list_node_value(objects2, node);
		if(obj->type == ASTEROID){
			asteroid_num2++;
			TEST_ASSERT(obj->size >= ASTEROID_MIN_SIZE && obj->size <= ASTEROID_MAX_SIZE);
		}	
	}
	TEST_ASSERT(asteroid_num1 == ASTEROID_NUM);
	TEST_ASSERT(asteroid_num2 == ASTEROID_NUM);

	list_destroy(objects1);
	list_destroy(objects2);

	TEST_ASSERT(info->spaceship->position.x == 0);
	TEST_ASSERT(info->spaceship->position.y == 0);

}

void test_state_update() {
	State state = state_create();
	TEST_ASSERT(state != NULL && state_info(state) != NULL);

	// Πληροφορίες για τα πλήκτρα (αρχικά κανένα δεν είναι πατημένο)
	struct key_state keys = { false, false, false, false, false, false, false };
	
	// Χωρίς κανένα πλήκτρο, το διαστημόπλοιο παραμένει σταθερό με μηδενική ταχύτητα
	state_update(state, &keys);

	TEST_ASSERT( vec2_equal( state_info(state)->spaceship->position, (Vector2){0,0}) );
	TEST_ASSERT( vec2_equal( state_info(state)->spaceship->speed,    (Vector2){0,0}) );

	// Με πατημένο το πάνω βέλος, η ταχήτητα αυξάνεται ενώ το διαστημόπλοιο παραμένει για την ώρα ακίνητο
	keys.up = true;
	state_update(state, &keys);

	TEST_ASSERT( vec2_equal( state_info(state)->spaceship->position, (Vector2){0,0}) );
	TEST_ASSERT( vec2_equal( state_info(state)->spaceship->speed,    (Vector2){0, SPACESHIP_ACCELERATION}) );

	// Προσθέστε επιπλέον ελέγχους
	
	//Έλεγχος οτι το διαστημόπλοιο κοιτά πρως τα επάνω
	TEST_ASSERT(vec2_equal(state_info(state)->spaceship->orientation, (Vector2){0, 1}));

	//Πάτημα πλήκτρου left
	keys.left = true;
	state_update(state, &keys);

	TEST_ASSERT(state_info(state)->spaceship->orientation.x < 0); 
    TEST_ASSERT(state_info(state)->spaceship->orientation.y > 0); 

	//Πάτημα πλήκτρου right
	keys.right = true;
	state_update(state, &keys);

	TEST_ASSERT(state_info(state)->spaceship->orientation.x < 0);
    TEST_ASSERT(state_info(state)->spaceship->orientation.y > 0); 


	//Έλεγχος οτι δεν είναι σε παύση
	TEST_ASSERT(state_info(state)->paused == false);

	//Πάτημα πλήκτρου p
	keys.p = true;
	state_update(state, &keys);

	TEST_ASSERT(state_info(state)->paused == true);

	//Αφήνουμε το πλήκτρο p
	keys.p = false;
	state_update(state, &keys);

	TEST_ASSERT(state_info(state)->paused == true);

	//Πάτημα πλήκτρου n
	keys.n = true;
	state_update(state, &keys);

	TEST_ASSERT(state_info(state)->paused == false);

	//Αφήνουμε το πλήκτρο n
	keys.n = false;
	state_update(state, &keys);

	TEST_ASSERT(state_info(state)->paused == false);

	//Έλεγχος αν υπάρχουν ASTEROID_NUM αστεροειδείς κοντά στο διαστημόπλοιο
	Vector2 spaceship_position = state_info(state)->spaceship->position;
	List objects = state_objects(state, (Vector2){state_info(state)->spaceship->position.x - ASTEROID_MAX_DIST, state_info(state)->spaceship->position.y - ASTEROID_MAX_DIST}, (Vector2){state_info(state)->spaceship->position.x + ASTEROID_MAX_DIST, state_info(state)->spaceship->position.y + ASTEROID_MAX_DIST});
	ListNode node = list_first(objects);
	int asteroid_count = 0;
	while(node){
		Object obj = list_node_value(objects, node);
		if(obj != NULL && obj->type == ASTEROID){
			double distance = vec2_distance(spaceship_position, obj->position);
			if(distance <= ASTEROID_MAX_DIST){
				asteroid_count++;
			}
		}
		node = list_next(objects, node);
	}
	list_destroy(objects);
	TEST_ASSERT(asteroid_count >= ASTEROID_NUM);

	//Έλεγχος συγκρουσεων
	List objs = state_objects(state, (Vector2){state_info(state)->spaceship->position.x - ASTEROID_MAX_DIST, state_info(state)->spaceship->position.y - ASTEROID_MAX_DIST}, (Vector2){state_info(state)->spaceship->position.x + ASTEROID_MAX_DIST, state_info(state)->spaceship->position.y + ASTEROID_MAX_DIST});
	int points = state_info(state)->score;
	for(ListNode node = list_first(objs); node != LIST_EOF; node = list_next(objs, node)){
		Object obj = list_node_value(objs, node);
		if(obj == NULL){
			continue;
		}
		if(obj->type == ASTEROID && obj->position.x == state_info(state)->spaceship->position.x){
			points -= points / 2;
			TEST_ASSERT(state_info(state)->score == points);
		}else if(obj->type == BULLET){
			for(ListNode n = list_first(objs); n != LIST_EOF; n = list_next(objs, n)){
				Object obj_n = list_node_value(objs, n);
				if(obj_n == NULL){
					continue;
				}
				if(obj_n->type == ASTEROID && CheckCollisionCircles(obj_n->position, obj_n->size, obj->position, obj->size)){
					if((obj_n->size)/2 >= ASTEROID_MIN_SIZE){
						points += 2;
					}
					points -= 10;
					TEST_ASSERT(state_info(state)->score == points);
				}
			}
		}

	}
	list_destroy(objs);

}
	


// Λίστα με όλα τα tests προς εκτέλεση
TEST_LIST = {
	{ "test_state_create", test_state_create },
	{ "test_state_update", test_state_update },

	{ NULL, NULL } // τερματίζουμε τη λίστα με NULL
};

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <stdint.h>

#include "ADTVector.h"
#include "ADTList.h"
#include "ADTSet.h"
#include "state.h"
#include "vec2.h"


// Οι ολοκληρωμένες πληροφορίες της κατάστασης του παιχνιδιού.
// Ο τύπος State είναι pointer σε αυτό το struct, αλλά το ίδιο το struct
// δεν είναι ορατό στον χρήστη.

struct state {
	Vector objects;			// περιέχει στοιχεία Object (αστεροειδείς, σφαίρες)
	struct state_info info;	// Γενικές πληροφορίες για την κατάσταση του παιχνιδιού
	int next_bullet;		// Αριθμός frames μέχρι να επιτραπεί ξανά σφαίρα
	float speed_factor;		// Πολλαπλασιαστής ταχύτητς (1 = κανονική ταχύτητα, 2 = διπλάσια, κλπ)
};


// Δημιουργεί και επιστρέφει ένα αντικείμενο

static Object create_object(ObjectType type, Vector2 position, Vector2 speed, Vector2 orientation, double size) {
	Object obj = malloc(sizeof(*obj));
	obj->type = type;
	obj->position = position;
	obj->speed = speed;
	obj->orientation = orientation;
	obj->size = size;
	return obj;
}

// Επιστρέφει έναν τυχαίο πραγματικό αριθμό στο διάστημα [min,max]

static double randf(double min, double max) {
	return min + (double)rand() / RAND_MAX * (max - min);
}

// Προσθέτει num αστεροειδείς στην πίστα (η οποία μπορεί να περιέχει ήδη αντικείμενα).
//
// ΠΡΟΣΟΧΗ: όλα τα αντικείμενα έχουν συντεταγμένες x,y σε ένα καρτεσιανό επίπεδο.
// - Η αρχή των αξόνων είναι η θέση του διαστημόπλοιου στην αρχή του παιχνιδιού
// - Στο άξονα x οι συντεταγμένες μεγαλώνουν προς τα δεξιά.
// - Στον άξονα y οι συντεταγμένες μεγαλώνουν προς τα πάνω.

static void add_asteroids(State state, int num) {
	for (int i = 0; i < num; i++) {
		// Τυχαία θέση σε απόσταση [ASTEROID_MIN_DIST, ASTEROID_MAX_DIST]
		// από το διστημόπλοιο.
		//
		Vector2 position = vec2_add(
			state->info.spaceship->position,
			vec2_from_polar(
				randf(ASTEROID_MIN_DIST, ASTEROID_MAX_DIST),	// απόσταση
				randf(0, 2*PI)									// κατεύθυνση
			)
		);

		// Τυχαία ταχύτητα στο διάστημα [ASTEROID_MIN_SPEED, ASTEROID_MAX_SPEED]
		// με τυχαία κατεύθυνση.
		//
		Vector2 speed = vec2_from_polar(
			randf(ASTEROID_MIN_SPEED, ASTEROID_MAX_SPEED) * state->speed_factor,
			randf(0, 2*PI)
		);

		Object asteroid = create_object(
			ASTEROID,
			position,
			speed,
			(Vector2){0, 0},								// δεν χρησιμοποιείται για αστεροειδείς
			randf(ASTEROID_MIN_SIZE, ASTEROID_MAX_SIZE)		// τυχαίο μέγεθος
		);
		vector_insert_last(state->objects, asteroid);
	}
}

// Δημιουργεί και επιστρέφει την αρχική κατάσταση του παιχνιδιού

State state_create() {
	// Δημιουργία του state
	State state = malloc(sizeof(*state));

	// Γενικές πληροφορίες
	state->info.paused = false;				// Το παιχνίδι ξεκινάει χωρίς να είναι paused.
	state->speed_factor = 1;				// Κανονική ταχύτητα
	state->next_bullet = 0;					// Σφαίρα επιτρέπεται αμέσως
	state->info.score = 0;				// Αρχικό σκορ 0

	// Δημιουργούμε το vector των αντικειμένων, και προσθέτουμε αντικείμενα
	state->objects = vector_create(0, NULL);

	// Δημιουργούμε το διαστημόπλοιο
	state->info.spaceship = create_object(
		SPACESHIP,
		(Vector2){0, 0},			// αρχική θέση στην αρχή των αξόνων
		(Vector2){0, 0},			// μηδενική αρχική ταχύτητα
		(Vector2){0, 1},			// κοιτάει προς τα πάνω
		SPACESHIP_SIZE				// μέγεθος
	);

	// Προσθήκη αρχικών αστεροειδών
	add_asteroids(state, ASTEROID_NUM);

	return state;
}

// Επιστρέφει τις βασικές πληροφορίες του παιχνιδιού στην κατάσταση state

StateInfo state_info(State state) {
	return &state->info;
}

//Το SetItem είναι η δομή δεδομένων που χρησιμοποιείται για να αποθηκεύσει τα αντικείμενα στο σύνολο Set
//Η δομή SetItem περιέχει ένα αντικείμενο Object, το οποίο είναι το πραγματικό αντικείμενο που θέλουμε να αποθηκεύσουμε στο σύνολο.
typedef struct{
	Object obj;
}SetItem;

//Δημιουργία SetItem για την προσθήκη στο σύνολο
SetItem* create_item(Object obj){
	SetItem* item = (SetItem*)malloc(sizeof(SetItem));
	if(item != NULL){
		item->obj = obj;
	}
	return item;
}

int compare(void* a, void* b){
	SetItem* item1 = (SetItem*)a;
	SetItem* item2 = (SetItem*)b;
	Object obj1 = item1->obj;
	Object obj2 = item2->obj;

	if(obj1->position.x < obj2->position.x){
		return -1;
	}else if(obj1->position.x > obj2->position.x){
		return 1;
	}else{
		if(obj1->position.y < obj2->position.y){
			return -1;
		}else if(obj1->position.y > obj2->position.y){
			return 1;
		}else{
			if((uintptr_t)a < (uintptr_t)b){
				return -1;
			}else if((uintptr_t)a > (uintptr_t)b){
				return 1;
			}else{
				return 0;
			}
		}
	}
}


List state_objects(State state, Vector2 top_left, Vector2 bottom_right){
    List res = list_create(NULL);

	Set set = set_create(compare, NULL);
	if(set == NULL){
		return res;
	}

	for(int i = 0; i < vector_size(state->objects); i++){
		Object obj = vector_get_at(state->objects, i);
		if(obj->position.x >= top_left.x && obj->position.x <= bottom_right.x
		   && obj->position.y >= top_left.y && obj->position.y <= bottom_right.y){

			SetItem* item = create_item(obj);
			if(item != NULL && set_find(set, item) == NULL){
				set_insert(set, item);
				list_insert_next(res, LIST_BOF, obj);
			}else{
				free(item);
			}
		}
	}

	set_destroy(set);
	return res;

    
}

void state_update(State state, KeyState keys) {
	// Προς υλοποίηση

	if(state->info.paused == true){
		if(keys->n){
			state->info.paused = false;
		}
		return;
	}
	if(keys->p){
		state->info.paused = true;
		return;
	}

	if(keys->left){
		state->info.spaceship->orientation = vec2_rotate(state->info.spaceship->orientation, SPACESHIP_ROTATION);
	}
	if(keys->right){
		state->info.spaceship->orientation = vec2_rotate(state->info.spaceship->orientation, -SPACESHIP_ROTATION);
	}

	if(keys->up){
		Vector2 acceleration = vec2_scale(state->info.spaceship->orientation, SPACESHIP_ACCELERATION);
		state->info.spaceship->speed = vec2_add(state->info.spaceship->speed, acceleration);
	} else{
 		if(vec2_magnitude(state->info.spaceship->speed) > 0) {
			state->info.spaceship->speed = vec2_scale(state->info.spaceship->speed, SPACESHIP_SLOWDOWN);
		}else{
			state->info.spaceship->speed = vec2_scale(state->info.spaceship->speed, 0.0);
		}	
	}

	int asteroids = 0;
	for(int i = 0; i < vector_size(state->objects); i++){
		Object OBJ = vector_get_at(state->objects, i);
		if(OBJ != NULL && OBJ->type == ASTEROID && vec2_distance(OBJ->position, state->info.spaceship->position) <= ASTEROID_MAX_DIST){
			asteroids += 1;
		}
	}
	if(asteroids < ASTEROID_NUM){
		add_asteroids(state, ASTEROID_NUM - asteroids);
		state->info.score += ASTEROID_NUM - asteroids;
	}
	
	
	if(keys->space){
		if(state->next_bullet == 0){
			Vector2 bullet_speed = vec2_scale(state->info.spaceship->orientation, BULLET_SPEED);
			Object bullet = create_object(BULLET, state->info.spaceship->position, bullet_speed,  state->info.spaceship->orientation, BULLET_SIZE);
			vector_insert_last(state->objects, bullet);
			state->next_bullet = BULLET_DELAY;
		}
	}
	if(state->next_bullet > 0){
		state->next_bullet--;
	}
	

	for(int i = 0; i < vector_size(state->objects); i++){
		Object obj = vector_get_at(state->objects, i);

		if(obj == NULL){
			continue;
		}
		if((vec2_distance(obj->position, state->info.spaceship->position) > SCREEN_WIDTH * 2 || vec2_distance(obj->position, state->info.spaceship->position) > SCREEN_HEIGHT * 2)){
			continue;
		}

		if(obj->type == ASTEROID && obj->position.x == state->info.spaceship->position.x){
			vector_set_at(state->objects, i, NULL);
			state->info.score -= (state->info.score) / 2; 
		}else if(obj->type == BULLET){
			for(int j = 0; j < vector_size(state->objects); j++){
				Object new_obj = vector_get_at(state->objects, j);

				if(new_obj == NULL){
					continue;
				}
				if((vec2_distance(obj->position, state->info.spaceship->position) > SCREEN_WIDTH * 2 || vec2_distance(obj->position, state->info.spaceship->position) > SCREEN_HEIGHT * 2)){
					continue;
				}
				
				if(new_obj->type == ASTEROID && CheckCollisionCircles(new_obj->position, new_obj->size, obj->position, obj->size)){
					vector_set_at(state->objects, j, NULL);
					if((new_obj->size) / 2 >= ASTEROID_MIN_SIZE){
						for(int k = 0; k < 2; k++){
							Vector2 new_direction = {(float)(rand() % 100 - 50) / 50.0f, (float)(rand() % 100 - 50)};
							Vector2 new_speed = vec2_scale(new_obj->speed, 1.5 * state->speed_factor); 
							Object new_asteroid = create_object(ASTEROID, new_obj->position, new_speed, new_direction, (new_obj->size) / 2);
							vector_insert_last(state->objects, new_asteroid);
							state->info.score += 1;
						}
					}
					vector_set_at(state->objects, i, NULL);
					state->info.score -= 10;
				}
			}
		}		
	}
	
	//Θεωρώ οτι το speed_factor επιρεάζει μονο τους αστεροειδείς
	if(state->info.score % 100 == 0){
		state->speed_factor *= 1.1;
	}

}

// Καταστρέφει την κατάσταση state ελευθερώνοντας τη δεσμευμένη μνήμη.

void state_destroy(State state) {
	if(state == NULL){
		return;
	}
	
	//Απελευθέρωση διαστημοπλοίου
	free(state->info.spaceship);
	
	//Απελευθέρωση των αντικειμένων Object
	for(int i = 0; i < vector_size(state->objects); i++){
		Object obj = vector_get_at(state->objects, i);
		if(obj != NULL){
			free(obj);
		}
	}
	
	//Απεέυθέρωση του Vector
	vector_destroy(state->objects);

	//Απελευθέρωση κατάστατσης
	free(state);
	
}
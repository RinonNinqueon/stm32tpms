#ifndef MENU_H
#define MENU_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#define MENU_COUNT			7
#define MENU_MAIN_COUNT		13
#define MENU_ID_COUNT		5
#define MENU_SELECTED_BIT	0x80
#define MENU_ALERT_BIT		0x40
#define MENU_DIALOG_BIT		0x20

typedef struct {
	void (*MenuButtonUp)(uint8_t *, uint32_t *);
	void (*MenuButtonDown)(uint8_t *, uint32_t *);
	void (*MenuButtonMenu)(uint8_t *, uint32_t *);
	void (*MenuButtonExit)(uint8_t *, uint32_t *);
	void (*MenuDisplay)(uint8_t, uint32_t);
	void (*MenuGetStatusName)(char * );
} Menu_t;

typedef struct {
	uint8_t (*MenuItemGetMax)(void);
	uint8_t (*MenuItemGetValue)(void);
	void (*MenuItemSetValue)(uint8_t);
	void (*MenuItemGetString)(uint8_t, uint8_t, char * );
	void (*MenuItemGetName)(char *);
} MenuItem_t;

extern const Menu_t menu_idle;
extern const Menu_t menu_root;
extern const Menu_t menu_id;
extern const Menu_t menu_change;
extern const Menu_t menu_learn;
extern const Menu_t menu_id_list;
extern const Menu_t menu_graph;

enum {
	MENU_LEVEL_IDLE				= 0,
	MENU_LEVEL_MENU				= 1,
	MENU_LEVEL_ID				= 2,
	MENU_LEVEL_CHANGE			= 3,
	MENU_LEVEL_LEARN			= 4,
	MENU_LEVEL_ID_LIST			= 5,
	MENU_LEVEL_GRAPH			= 6,
};

enum {
	MENU_ITEM_PROTOCOL	= 0,
	MENU_ITEM_ID_SETUP	= 1,
	MENU_ITEM_TIRE_SET	= 2,
	MENU_ITEM_USB		= 3,
	MENU_ITEM_TIMEOUT	= 4,
	MENU_ITEM_ALERT_L	= 5,
	MENU_ITEM_ALERT_H	= 6,
	MENU_ITEM_TEMP		= 7,
	MENU_ITEM_PRES		= 8,
	MENU_ITEM_LANG		= 9,
	MENU_ITEM_CONTRAST	= 10,
	MENU_ITEM_DEFAULT	= 11,
	MENU_ITEM_RESTART	= 12
};

enum {
	MENU_ITEM_TIRE_FL	= 0,
	MENU_ITEM_TIRE_FR	= 1,
	MENU_ITEM_TIRE_RL	= 2,
	MENU_ITEM_TIRE_RR	= 3,
	MENU_ITEM_TIRE_SP	= 4,
	MENU_ITEM_TIRE_SE	= 5
};

#define MENU_VALUE_C		0
#define MENU_VALUE_F		1

#define MENU_VALUE_BAR		0
#define MENU_VALUE_PSI		1
#define MENU_VALUE_MPA		2

#define MENU_VALUE_RUS		0
#define MENU_VALUE_ENG		1

#define MENU_VALUE_NO		0
#define MENU_VALUE_YES		1

#define MENU_ON_SCREEN_SELECT	4
#define MENU_ON_SCREEN_DISPL	5

void menu_init(void);
void menu_routine(void);
void menu_get_string(uint8_t selected, char * str);
void menu_enter(uint8_t new_menu_level);
void menu_display(void);
uint8_t menu_get_selected(void);
uint8_t menu_get_value(void);

void menu_get_value_char(uint8_t selected, char * str);
uint8_t menu_get_max_value(uint8_t index);
uint32_t menu_load_value(uint8_t selected);
void menu_save_value(uint8_t selected, uint32_t value);
void menu_get_status_name(char * str);

uint8_t menu_get_level(void);

void menu_select(void);
void menu_deselect(void);
uint8_t menu_is_selected(void);

void menu_alert(void);
void menu_dealert(void);
uint8_t menu_is_alert(void);

void menu_dialog(void);
void menu_dedialog(void);
uint8_t menu_is_dialog(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MENU_H */

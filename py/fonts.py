from PIL import Image, ImageDraw, ImageFont
from fontTools.ttLib import TTFont

PHASE_ANALYSE = 0
PHASE_WRITE = 1
CHARACTERS = "!\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\]^_°abcdefghijklmnopqrstuvwxyz↑|↓~ЁёАБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдежзийклмнопрстуфхцчшщъыьэюя"
FG_COLOR=(0, 0, 0, 255)
BG_COLOR=(255, 255, 255, 0)

def has_glyph(font_path, char):
	font = TTFont(font_path)
	for table in font['cmap'].tables:
		if ord(char) in table.cmap.keys():
			return True
	return False

def font_to_array(font_path, font_size, outputfile, file_mode, mode_rle):
	if (mode_rle):
		print("---- Processing RLE ----")
	else:
		print("---- Processing ----")
	
	print("Open file {}".format(font_path))
	print("Font size {}".format(font_size))
	
	size_x = font_size
	size_y = font_size*2

	symbol_pos_array = []
	char_sizes = [[0]*4]*160

	font_x_start = size_x
	font_x_end = 0
	font_y_start = size_y
	font_y_end = 0

	array_size = 0

	for write_phase in range(2):
		with open(outputfile, file_mode, encoding='utf-8') as file:
			if (write_phase == PHASE_WRITE):
				print("Save as {}".format(outputfile))
				file.write("static const uint8_t Font{}x{}".format(size_x, size_y))
				if (mode_rle):
					file.write("RLE")
				file.write("_data [] = {\n")
				symbol_pos = 0
				
			symbol_number = 0
			
			for char in CHARACTERS:
				img = Image.new('L', (size_x, size_y), 0) 
				draw = ImageDraw.Draw(img)
				
				if (has_glyph(font_path, char)):
					font = ImageFont.truetype(font_path, font_size)
				else:
					font = ImageFont.truetype("arial.ttf", font_size)
					print("Character '{}' not found".format(char))
				draw.text((0, 0), char, font=font, fill=255)
				pixel_data = img.load()

				char_x_start = size_x
				char_x_end = 0
				char_y_start = size_y
				char_y_end = 0
				
				array_value = 0
				symbol_write_part = 0
				
				color_length = 0
				last_color = 0
				
				if (write_phase > 0):
					file.write("\t")
					symbol_pos_array.append(symbol_pos)

				if (write_phase == PHASE_ANALYSE):
					for y in range(size_y):
						for x in range(size_x):
							value = pixel_data[x, y]
							
							if (value > 0):
								if (x < char_x_start):
									char_x_start = x
								if (x > char_x_end):
									char_x_end = x
								if (y < char_y_start):
									char_y_start = y
								if (y > char_y_end):
									char_y_end = y

					if (char_x_start < font_x_start):
						font_x_start = char_x_start
					if (char_x_end > font_x_end):
						font_x_end = char_x_end
					if (char_y_start < font_y_start):
						font_y_start = char_y_start
					if (char_y_end > font_y_end):
						font_y_end = char_y_end
					
					char_size = [char_x_start, char_x_end, char_y_start, char_y_end]
					char_sizes[symbol_number] = char_size
					
				elif (write_phase == PHASE_WRITE):
					char_x_start = char_sizes[symbol_number][0]
					char_x_end   = char_sizes[symbol_number][1]
					char_y_start = char_sizes[symbol_number][2]
					char_y_end   = char_sizes[symbol_number][3]
					
					file.write("0x{:02x}, ".format(char_x_start))
					file.write("0x{:02x}, ".format(char_x_end))
					file.write("0x{:02x}, ".format(char_y_start))
					file.write("0x{:02x}, ".format(char_y_end))
					
					symbol_pos = symbol_pos + 4
					array_size = array_size + 4
					
					for y in range(char_y_start, char_y_end+1):
						for x in range(char_x_start, char_x_end+1):
							value = pixel_data[x, y]
							
							if (value > 0 and value < 0x0F):
								value = 0x10
							value = value >> 4
						
							if (symbol_write_part == 0 and mode_rle == 0):
								array_value = (value << 4) & 0xF0
								symbol_write_part = 1
							elif (symbol_write_part == 1 or mode_rle):
								if (mode_rle):
									if (last_color == value and color_length < 0x0F):
										color_length = color_length + 1
									else:
										array_value = ((color_length << 4) & 0xF0 )| (value & 0x0F)
										file.write("0x{:02x}, ".format(array_value))
										symbol_pos = symbol_pos + 1
										color_length = 0
										last_color = value
										array_size = array_size + 1
								else:
									array_value = array_value | (value & 0x0F)
									file.write("0x{:02x}, ".format(array_value))
									symbol_pos = symbol_pos + 1
									array_size = array_size + 1
									symbol_write_part = 0
					
					if (symbol_write_part == 1 or mode_rle):
						if (mode_rle):
							array_value = ((color_length << 4) & 0xF0 ) | (last_color & 0x0F)
						symbol_write_part = 0
						file.write("0x{:02x}, ".format(array_value))
						symbol_pos = symbol_pos + 1
						array_size = array_size + 1
				
					file.write("\t/* {} */\n".format(char))
#					print("{} x=({} - {}) y = ({} - {})]".format(char, char_x_start, char_x_end, char_y_start, char_y_end))
				symbol_number = symbol_number + 1
			
			if (write_phase == PHASE_WRITE):
				file.write("};");
				file.write("\t//size = {}\n\n".format(array_size))
				
				file.write("static const uint16_t Font{}x{}".format(size_x, size_y))
				if (mode_rle):
					file.write("RLE")
				file.write("_index [] = {\n\t")
				for idx in symbol_pos_array:
					file.write("0x{:04x}, ".format(idx))
					array_size = array_size + 2
				file.write("\n};\n\n")
				
				file.write("FontDef Font{}x{}".format(size_x, size_y))
				if (mode_rle):
					file.write("RLE")
				file.write(" = {");
				file.write("{}, {}, Font{}x{}".format(size_x, size_y, size_x, size_y))
				if (mode_rle):
					file.write("RLE")
				file.write("_data, Font{}x{}".format(size_x, size_y))
				if (mode_rle):
					file.write("RLE")
				file.write("_index, 0xFF};\n\n")
				
				print("Font\n  x = ({} - {})\n  y = ({} - {})".format(font_x_start, font_x_end, font_y_start, font_y_end))
				
				if (mode_rle):
					print("  Array size RLE {} bytes".format(array_size))
				else:
					print("  Array size {} bytes".format(array_size))
			
			size_x = font_x_end - font_x_start + 1
			size_y = font_y_end - font_y_start + 1


font_path = "Roboto\\static\\Roboto_Condensed-Regular.ttf"
output_path = "font14.c"
font_size = 14

font_to_array(font_path, font_size, output_path, "w", 0)
font_to_array(font_path, font_size, output_path, "a", 1)
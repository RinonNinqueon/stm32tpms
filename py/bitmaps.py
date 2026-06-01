from PIL import Image, ImageDraw, ImageFont

def bitmap_to_array(img_path, name, outputfile, file_mode, mode_rle):
	if (mode_rle):
		print("---- Processing {} RLE ----".format(name))
	else:
		print("---- Processing {} ----".format(name))
		
	print("Open file {}".format(img_path))
	img = Image.open(img_path)
	pixel_data = img.load()
	width, height = img.size
	
	print("Image size {}x{}px".format(width, height))

	array_size = 0
	symbol_write_part = 0

	with open(outputfile, file_mode, encoding='utf-8') as file:
		print("Save as {}".format(outputfile))
		file.write("static const uint8_t Bitmap")
		file.write(name)
		if (mode_rle):
			file.write("RLE")
		file.write("_data [] = {\n")
			
		file.write("\t")
		
		color_length = 0
		last_color = 0
				
		for y in range(height):
			newline = 0
			line_value = 0
			for x in range(width):
				r, g, b = pixel_data[x, y]
				value = (r + g + b) // 3
				
				if (value > 0 and value < 0x0F):
					value = 0x10
				value = value >> 4
				
				if (mode_rle and x == 0 and y == 0):
					last_color = value
					continue
				
				if (symbol_write_part == 0 and mode_rle == 0):
					array_value = (value << 4) & 0xF0
					symbol_write_part = 1
				elif (symbol_write_part == 1 or mode_rle):
					if (mode_rle):
						if (last_color == value and color_length < 0x0F):
							color_length = color_length + 1
						else:
							array_value = ((color_length << 4) & 0xF0 ) | (last_color & 0x0F)
							file.write("0x{:02x}, ".format(array_value))
							color_length = 0
							last_color = value
							array_size = array_size + 1
					else:
						array_value = array_value | (value & 0x0F)
						file.write("0x{:02x}, ".format(array_value))				
						array_size = array_size + 1
						symbol_write_part = 0
					
	#			if (value > 12):
	#				print("██", end='')
	#			elif (value > 9):
	#				print("▓▓", end='')
	#			elif (value > 6):
	#				print("▒▒", end='')
	#			elif (value > 3):
	#				print("░░", end='')
	#			if (value > 0):
	#				print("{:01x}".format(value), end='')
	#			else:
	#				print("__", end='')
	#		print()
			file.write("\n\t")
					
		if (symbol_write_part == 1 or mode_rle):
			if (mode_rle):
				array_value = ((color_length << 4) & 0xF0 ) | (last_color & 0x0F)
			symbol_write_part = 0
			file.write("0x{:02x}, ".format(array_value))
			array_size = array_size + 1
				
		file.write("\n")
		file.write("};");
		file.write("\t//size = {}\n\n".format(array_size))
		
		file.write("BitmapDef Bitmap{}".format(name));
		if (mode_rle):
			file.write("RLE")
		file.write(" = {");
		file.write("{}, {}, Bitmap{}".format(width, height, name));
		if (mode_rle):
			file.write("RLE")
		file.write("_data};\n\n");
		
		if (mode_rle):
			print("Array size RLE {} bytes".format(array_size))
		else:
			print("Array size {} bytes".format(array_size))

img_path = 'C:\\Users\\PC-15434\\STM32CubeIDE\\workspace_1.19.0\\tpms\\wireless.bmp'
output_path = "bitmap.c"
name = "Sun"
mode_rle = 1

bitmap_to_array(img_path, name, output_path, "w", 0)
bitmap_to_array(img_path, name, output_path, "a", 1)
*This project has been created as part of the 42 curriculum by yfirat.*

# get_next_line

## Description

**get_next_line**, bir dosya tanımlayıcısından (`file descriptor`) her çağrıldığında temiz bir şekilde sadece bir satır okumayı amaçlayan bir 42 okul müfredatı projesidir. Projenin temel amacı; dinamik hafıza yönetimi, `static` değişkenlerin davranışı, tampon bellek (`buffer`) kullanımı ve dosya okuma işlemlerinin (`read`) C dilindeki derinliklerini kavramaktır. 

Bu proje, büyük verileri veya log dosyalarını parça parça işlemek için bellek dostu bir çözüm sunar.

---

## Algorithm & Technical Choices

Bu projede, verileri takip etmek ve fonksiyon çağrıları arasında kaybetmemek için standart bir `char *` yerine, **özelleştirilmiş tek bir `static struct` nesnesi** kullanılmıştır. 

### Algoritmanın İşleyiş Mantığı:

1. **Bellek Yönetimi ve Statik Yapı:** `get_next_line` ilk çağrıldığında, `t_list` yapısında tek bir statik nesne (`node`) oluşturulur. Bu yapı içerisindeki `store` pointer'ı, dosyadan okunan ama henüz `main` fonksiyonuna gönderilmeyen tüm geçmiş verileri saklar.

2. **Dinamik Okuma (Buffer):** `BUFFER_SIZE` boyutunda bir geçici bellek (`node->buffer`) tahsis edilir. İçeride bir satır sonu karakteri (`\n`) bulunana kadar `read()` fonksiyonu ile döngüsel okuma yapılır. Okunan her parça `ft_strjoin` yardımıyla `node->store` içine eklenir.

3. **Satır Ayıklama (`get_line`):** `node->store` içinde `\n` bulunduğunda veya dosya sonuna (`EOF`) ulaşıldığında, ilk karakterden `\n` karakterine kadar olan kısım (`\n` dahil) yeni bir string olarak ayrıştırılır ve geri döndürülmek üzere hazırlanır.

4. **Kalanı Koruma (`update_buffer`):** Gönderilen satırdan arta kalan metin, statik yapı içinde bir sonraki `get_next_line` çağrısında kullanılmak üzere `node->store` içerisine güncellenerek kopyalanır. Eski `store` belleği sızıntıları önlemek için `free` edilir.

5. **Hafıza Sızıntısı Koruması:** Dosya sonuna gelindiğinde ve okunacak hiçbir şey kalmadığında (`node->store[0] == '\0'`), statik nesnenin kendisi de dahil olmak üzere ayrılan tüm dinamik alanlar temizlenir (`free`), statik pointer `NULL` yapılır ve hafıza tamamen serbest bırakılır.

---

## Instructions

### Compilation

Bu proje bir kütüphane mantığıyla tasarlandığı için doğrudan bir `main` fonksiyonu içermez. Projenizi test etmek için bir `main.c` oluşturduktan sonra aşağıdaki komut yardımıyla derleyebilirsiniz. Aşağıda olan C kodları `main.c` dosyasına atılarak kullanılabilir.

```C
#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

int	main(void)
{
	char	*tmp;
	int		fd;

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
		printf("Dosya açılamadı!\n");
	tmp = get_next_line(fd);
	while (tmp)
	{
		printf("%s", tmp);
		free(tmp);
		tmp = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Execution

Derleme aşamasından sonra oluşan gnl dosyasını aşağıdaki çalıştırarak çıktılara bakabilirsiniz.

```bash
./gnl <dosya_adi> || ./gnl
```

### Resources

#### Documentation & References

- **Unix Standartları:** `read()`, `malloc()` ve `free()` fonksiyonlarının man sayfaları (`man 2 read`, `man 3 malloc`) ve GeekforGeeks read sayfaları

	[GeekforGeeks read Functions](https://www.geeksforgeeks.org/linux-unix/read-command-in-linux-with-examples/)

	[GeekforGeeks Dynamic Allcation](https://www.geeksforgeeks.org/c/dynamic-memory-allocation-in-c-using-malloc-calloc-free-and-realloc/)

- **C Static Variables, FD ve Read Functions:** Static değişken, read fonksiyonu ve file descriptorların incelendiği sayfalar.

	[Static Variables](https://www.geeksforgeeks.org/static-variables-in-c/) : Statik değişkenlerin ömrü ve kapsamı hakkında temel bilgiler.

	[File Descriptor & Read Functions](https://man7.org/linux/man-pages/man2/read.2.html) : `read` fonksiyonunun sistem çağrısının dönüş değerleri ve dosya tanımlayıcılarının işleyişleri üstüne man sayfası.

### AI USAGE

Bu projenin geliştirilme sürecinde yapay zeka (AI) aktif bir asistan olarak kullanılmıştır. AI kullanımı şu spesifik görevlerde yoğunlaşmıştır:

- **Hata Ayıklama:**: Proje yazılırken bir çok hatayla karşılaşıldığından inceleme sonrasında doğrulama açısından hata ayıklama yaparak sorunlar giderilmiştir.

- **README.md:** README.md yazılırken yapay zekadan taslak olarak esinlenerek yazılmıştır.

- **Edge Caseler:** Projede ki caselere göre savunmacı bir programlama amaçlandığından edge caseler öğrenilirken kullanıldı.
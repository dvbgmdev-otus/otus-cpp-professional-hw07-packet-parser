# ДЗ-07. Парсер пакетных команд
https://otusmetodist.yonote.ru/share/2cb07ace-75b1-48fe-b6fd-259b39f6025a/doc/7-parser-paketnyh-komand-5hPBIet4Pt

## Планируемая структура

```text
src/
  main.cpp

  app.h
  app.cpp

  cli_args.h
  cli_args.cpp

  command_block.h

  command_reader.h
  command_reader.cpp

  bulk_processor.h
  bulk_processor.cpp

  bulk_format.h
  bulk_format.cpp

  bulk_writer.h
  bulk_writer.cpp
```

## Ответственности модулей

```text
main.cpp
  Точка входа.
  Только вызывает run_app(argc, argv, std::cin, std::cout, std::cerr).

app.h / app.cpp
  Оркестратор приложения.
  Разбирает CLI через cli_args.
  Создает reader, processor, writers.
  Связывает компоненты callback-ами.
  Запускает чтение команд.
  Возвращает exit code.

cli_args.h / cli_args.cpp
  Разбор аргументов командной строки.
  Проверяет, что передан ровно один параметр.
  Проверяет, что параметр является положительным целым числом.
  Возвращает block_size либо ошибку разбора.

command_block.h
  Простая модель готового блока команд.
  Хранит команды и timestamp первой команды блока.

command_reader.h / command_reader.cpp
  Читает команды из std::istream построчно.
  Не знает про bulk-логику.
  На каждую строку вызывает on_command(line).
  После EOF вызывает on_finish().

bulk_processor.h / bulk_processor.cpp
  Содержит бизнес-логику пакетирования.
  Обрабатывает статические блоки размера N.
  Обрабатывает динамические блоки через { и }.
  При готовности блока вызывает on_block(CommandBlock).
  Не знает про stdin, stdout, stderr, файлы и CLI.

bulk_format.h / bulk_format.cpp
  Форматирует CommandBlock в строку:
  bulk: cmd1, cmd2, cmd3

bulk_writer.h / bulk_writer.cpp
  Содержит вывод готовых блоков.
  ConsoleWriter пишет отформатированный блок в std::ostream.
  FileWriter пишет отформатированный блок в bulk<timestamp>.log.
```

## Поток данных

```text
main
  -> run_app
    -> parse_cli_args
    -> CommandReader
      -> BulkProcessor
        -> CommandBlock
          -> ConsoleWriter
          -> FileWriter
```

## Связи между модулями

```text
main.cpp
  зависит от app.h

app.*
  зависит от cli_args, command_reader, bulk_processor, bulk_writer

command_reader.*
  зависит только от std::istream и callback-ов

bulk_processor.*
  зависит от command_block и callback-а готового блока

bulk_writer.*
  зависит от command_block и bulk_format

bulk_format.*
  зависит от command_block

cli_args.*
  самостоятельный модуль
```
